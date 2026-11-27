#ifndef QUERYPLAN_H
#define QUERYPLAN_H

#include <string>
#include <vector>

struct sqlite3;

namespace queryplan {
struct Step {
  int id;
  int parentId;
  std::string detail;
};

struct Result {
  std::vector<Step> steps;
  std::string error;
};

Result inspect(sqlite3 *db, const std::string &sql);
} // namespace queryplan

#endif