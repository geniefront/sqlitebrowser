#include "QueryPlan.h"

#include <cctype>
#include <memory>
#include <sqlite3.h>
#include <string>

namespace {
const char *skipTrivia(const char *text, bool semicolons = false) {
  for (;;) {
    if (std::isspace(static_cast<unsigned char>(*text)) ||
        (semicolons && *text == ';')) {
      ++text;
    } else if (text[0] == '-' && text[1] == '-') {
      text += 2;
      while (*text && *text != '\n') {
        ++text;
      }
    } else if (text[0] == '/' && text[1] == '*') {
      text += 2;
      while (*text && !(text[0] == '*' && text[1] == '/')) {
        ++text;
      }
      if (*text) {
        text += 2;
      }
    } else {
      return text;
    }
  }
}

using Statement = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;
} // namespace

queryplan::Result queryplan::inspect(sqlite3 *db, const std::string &sql) {
  if (!db || sql.find('\0') != std::string::npos) {
    return {{}, "Open a database and provide a valid SQL statement."};
  }

  const char *start = skipTrivia(sql.c_str());
  std::string keyword;
  for (const char *p = start; std::isalpha(static_cast<unsigned char>(*p));
       ++p) {
    keyword += static_cast<char>(std::toupper(static_cast<unsigned char>(*p)));
  }
  if (keyword != "SELECT" && keyword != "WITH") {
    return {{},
            "Select statements are the only statements that can be inspected."};
  }
  sqlite3_stmt *raw = nullptr;
  const char *tail = nullptr;
  const int prepareStatus = sqlite3_prepare_v2(db, start, -1, &raw, &tail);
  Statement selected(raw, &sqlite3_finalize);
  if (prepareStatus != SQLITE_OK || !selected) {
    return {{}, sqlite3_errmsg(db)};
  }
  if (*skipTrivia(tail, true) || !sqlite3_stmt_readonly(selected.get())) {
    return {{}, "Only one statement can be inspected at a time."};
  }
  selected.reset();

  const std::string explain = std::string("EXPLAIN QUERY PLAN ") + start;
  raw = nullptr;
  const int explainStatus =
      sqlite3_prepare_v2(db, explain.c_str(), -1, &raw, nullptr);
  Statement plan(raw, &sqlite3_finalize);
  if (explainStatus != SQLITE_OK || !plan) {
    return {{}, sqlite3_errmsg(db)};
  }
  Result result;
  int stepStatus;
  while ((stepStatus = sqlite3_step(plan.get())) == SQLITE_ROW) {
    Step step;
    step.id = sqlite3_column_int(plan.get(), 0);
    step.parentId = sqlite3_column_int(plan.get(), 1);
    step.detail =
        reinterpret_cast<const char *>(sqlite3_column_text(plan.get(), 3));
    result.steps.push_back(std::move(step));
  }
  if (stepStatus != SQLITE_DONE) {
    return {{}, sqlite3_errmsg(db)};
  }
  return result;
}