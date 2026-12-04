local dir = arg[0]:match("(.*[/\\])") or ""

local barcodes = {}
for line in io.lines(dir .. "../inputs/dayfour.txt") do
	if line ~= "" then
		table.insert(barcodes, line)
	end
end

local part1 = 0
for _, barcode in ipairs(barcodes) do
	local length = 1
	while true do
		local works = true
		for i = 1, #barcode do
			for j = 1, #barcode do
				local a = barcode:sub(i, i)
				local b = barcode:sub(j, j)
				if i % length == j % length and a ~= "?" and b ~= "?" and a ~= b then
					works = false
				end
			end
		end
		if works then
			break
		end
		length = length + 1
	end
	part1 = part1 + length
end

print("Part 1: " .. part1)

local chars = {}
for _, barcode in ipairs(barcodes) do
	for i = 1, #barcode do
		table.insert(chars, barcode:sub(i, i))
	end
end

local part2 = 1
while true do
	local works = true
	for i = 1, #chars do
		local j = i + part2
		while j <= #chars do
			if chars[i] ~= "?" and chars[j] ~= "?" and chars[i] ~= chars[j] then
				works = false
			end
			j = j + part2
		end
	end
	if works then
		break
	end
	part2 = part2 + 1
end

print("Part 2: " .. part2)
