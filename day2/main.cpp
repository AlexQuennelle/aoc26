#include <algorithm>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <unordered_map>
#include <vector>

constexpr std::array<char, 7> testData{
	"obbvb ",
	// "roygbv",
	// "vbgyor",
	// "vvvvvv",
	// "rybryb",
};

constexpr auto toNum(const char a) -> int
{
	switch (a)
	{
	case 'r':
		return 1;
	case 'o':
		return 2;
	case 'y':
		return 3;
	case 'g':
		return 4;
	case 'b':
		return 5;
	case 'v':
		return 6;
	default:
		return 0;
	}
}

auto main() -> int
{
	int acc1{1};
	int acc2{1};
	std::unordered_map<int, std::string> priorities;
	std::unordered_map<char, int> bank;
	for (const auto c : "roygbv")
	{
		namespace r = std::ranges;
		namespace rv = std::ranges::views;
		priorities[toNum(c)] = std::string_view("roygbvroygbv")
							   | rv::drop(toNum(c) - 1)
							   | rv::reverse
							   | rv::take(6)
							   | r::to<std::string>();
		priorities[toNum(c)].insert(0, 1, c);
	}
	// for (const auto c : testData)
	// {
	// 	if (c == ' ' || c == '\0')
	// 		continue;
	//
	// 	bank[c] += 1;
	//
	// 	int d{
	// 		toNum(c) - (acc1 % 6),
	// 	};
	// 	d = ((d + 6) % 6);
	// 	d += d == 0 ? 6 : 0;
	// 	acc1 += d;
	// }
	std::ifstream inputFile{INPUT_DIR "/day2.txt"};
	if (inputFile.is_open())
	{
		char c{};
		while (inputFile >> c)
		{
			if (c == ' ' || c == '\0')
				continue;

			bank[c] += 1;

			int d{
				toNum(c) - (acc1 % 6),
			};
			d = ((d + 6) % 6);
			d += d == 0 ? 6 : 0;
			acc1 += d;
		}
	}
	bool doneTravel{false};
	while (!doneTravel)
	{
		doneTravel = true;
		int pos = acc2 % 6;
		pos += acc2 == 0 ? 6 : 0;
		for (const auto a : priorities[pos])
		{
			if (bank[a] != 0)
			{
				bank[a] -= 1;
				int d{
					(((toNum(a) + 6) - pos) + 6) % 6,
				};
				d += d == 0 ? 6 : 0;
				acc2 += d;
				doneTravel = false;
				break;
			}
		}
	}
	acc1 -= 1;
	acc2 -= 1;
	std::println("Part 1: {}", acc1);
	std::println("Part 2: {}", acc2);
}
