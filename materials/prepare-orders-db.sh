#!/usr/bin/env bash
set -euo pipefail

directory="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
output="${1:-$HOME/Documents/GitHub/db4s-orders-demo.sqlite}"
if [[ -e "$output" || -L "$output" ]]; then
  printf 'Choose a new database path: %s\n' "$output" >&2
  exit 1
fi
mkdir -p "$(dirname "$output")"
sqlite3 -bail "$output" < "$directory/orders.sql"
printf 'Demo database: %s\n' "$output"
