-- tables
-- create tables with the constructor expression {}
a = {}
k = "x"
a[k] = 10 -- new entry with key "x" and value 10
a[20] = "great" -- new entry with key 20 and value "great"
k = 20
-- a[k] -- great
a["x"] = a["x"] + 1
-- a["x"] -- 11

-- table is always anonymous, there is no fixed relationship between a        
-- variable that hold a table and the table itself
-- tables are aliased
-- when a program no longer has references to a table, it will be freed
-- from memory

