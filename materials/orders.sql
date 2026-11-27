DROP TABLE IF EXISTS orders;
CREATE TABLE orders (
  id INTEGER PRIMARY KEY,
  lookup_code TEXT NOT NULL,
  status TEXT NOT NULL
);
WITH RECURSIVE ids(n) AS (
  SELECT 1 UNION ALL SELECT n + 1 FROM ids WHERE n < 12000
)
INSERT INTO orders(id, lookup_code, status)
SELECT n, printf('W-%05d', n),
       CASE WHEN n % 7 = 0 THEN 'pending' ELSE 'shipped' END
FROM ids;
