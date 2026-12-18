-- factorial function
function fact(n)
    if n == 0 then
        return 1
    else
        return n * fact(n - 1)
    end
end

print("Enter a number: ")
a = io.read("*n")
print(fact(a))

-- we can use the -i option to instruct Lua to start an interactive session
-- after running a given chunk cool!

-- another way to run chunks is with function dofile() which immediately
-- executes a file
function norm(x, y)
    return math.sqrt(x^2 + y^2)
end

function twice(x)
    return 2.0 * x
end

--[[a miulti line
    long comment
]]

--[[
we can activate and reactivate code with one hyphen like this
--]]

--[[
there are eight primitive types in Lua
> type(nil)             --> nil
> type(true)            --> boolean
> type(10.4 * 3)        --> number
> type("Hello world")   --> string
> type(io.stdin)        --> userdata
> type(print)           --> function
> type(type)            --> function
> type({})              --> table
> type(type(X))         --> string
]]


--[[
useful idioms
x = x or v   <---->    if not x then x = v end
((a and b) or c) / (a and b or c)  given that and has precidence over or is
the same as a ? b : c in C
we can select the max of two numbers like (x > y) and x or y
]]


--[[
consider the following expression:
(x and y and (not z)) or ((not y) and x)

are the parenthesis necessary? would you reccomend their use in the expression?

]]
