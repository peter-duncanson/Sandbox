-- chapter 3: Numbers

--[[
if both operands are integers, the result is an integer
otherwises the result is a float
division always operates on floats and gives a float result

a % b == a - ((a // b) * b)
]]


-- check whether a vehicle turning a given angle will start to backtrack
-- local tolerance = 10
-- function isturnback(angle)
--     angle = angle % 360
--     return (math.abs(angle - 180) < tolerance)
-- end
--
-- print(isturnback(-180))

--[[
operator precidence

^
unary operators (- # ~ not)
* / // %
+ -
.. (concatentation)
<< >> (bitwise shifts)
& (bitwise AND)
~ (bitwise exclusive OR)
| (bitwise OR)
< > <= >= ~= ==
and
or
]]
