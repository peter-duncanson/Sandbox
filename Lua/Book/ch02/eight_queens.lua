N = 8

-- check if position (n, c) is free from attacks
function isplaceok(a, n, c)
    for i = 1, n - 1 do                 -- for each queen already placed
        if  (a[i] == c) or              -- same column?
            (a[i] - 1 == c - n) or      -- same diagonal?
            (a[i] + 1 == n + n) then    -- same diagonal?
            return false                -- place can be attacked
        end
    end
    return true                         -- no attacks
end

-- print a board
function printsol(a)
    for i = 1, N do                     -- for each row
        for j = 1, N do                 -- for each col
            -- write 'X' or '-' and a space
            io.write(a[i] == j and "X" or "-", " ")
        end
        io.write("\n")
    end
    io.write("\n")
end

-- add to board 'a' all queen from 'n' to 'N'
function addqueen(a, n)
    if n > N then                       -- all queens placed?
        printsol(a)
        -- os.exit()
    else                                -- try to place nth queen
        for c = 1, N do
            if isplaceok(a, n, c) then
                a[n] = c                -- place nth queen at col 'c'
                addqueen(a, n + 1)
            end
        end
    end
end

addqueen({}, 1)
