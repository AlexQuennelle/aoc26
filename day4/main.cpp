#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <vector>

namespace r = std::ranges;
namespace rv = std::ranges::views;

const std::vector<std::string> testData{
	"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???",
};

auto CheckEqual(const auto& a, const auto& b) -> bool
{
	auto comp = [](auto& pair) -> bool
	{
		if (pair.first == '?' || pair.second == '?')
			return true;
		return pair.first == pair.second;
	};
	auto zip = rv::zip(a, b) | r::to<std::vector<std::pair<char, char>>>();
	return r::all_of(zip, comp);
}

auto CheckRange(const auto& r) -> bool
{
	for (const auto [refstr, i] : rv::zip(r, rv::iota(1u)))
	{
		auto ref{refstr | r::to<std::string>()};
		for (const auto substr : r | rv::drop(i))
		{
			auto comp{substr | r::to<std::string>()};
			if (!CheckEqual(ref, comp))
			{
				return false;
			}
		}
	}
	return true;
}

auto main() -> int
{
	int instructions{0};
	int instructions2{0};
	// for (const auto& str : testData)
	// {
	// 	for (const auto i : rv::iota(1u, str.length()))
	// 	{
	// 		auto test = str | rv::chunk(i);
	// 		if (CheckRange(test))
	// 		{
	// 			instructions += i;
	// 			break;
	// 		}
	// 	}
	// }
	std::ifstream inputFile{INPUT_DIR "/day4.txt"};
	if (inputFile.is_open())
	{
		std::string str{};
		std::string s2{};
		while (inputFile >> str)
		{
			s2.append(str);
			for (const auto i : rv::iota(1u, str.length() + 1))
			{
				auto test = str | rv::chunk(i);
				if (CheckRange(test))
				{
					instructions += i;
					break;
				}
			}
		}

		for (const auto i : rv::iota(1u, s2.length() + 1))
		{
			auto test = s2 | rv::chunk(i);
			if (CheckRange(test))
			{
				instructions2 = i;
				break;
			}
		}
	}
	std::println("Part 1: {}", instructions);
	std::println("Part 2: {}", instructions2);
}
