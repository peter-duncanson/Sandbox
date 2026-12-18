-- strings

-- string in lua are immutable
local a = "one string"
local b = string.gsub(a, "one", "another")
print(a)
print(b)

-- we can get the length (in bytes) of the string with the length operator #
print(#a)
print(#b)

-- concatenate strings
local a = "hello" .. "world"
local b = "result is " .. 3


