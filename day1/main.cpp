#include <algorithm>
#include <filesystem>
#include <fstream>
#include <print>
#include <ranges>
#include <unordered_map>
#include <vector>

constexpr std::array<int, 21> testData{
	57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
	76, 43, 78, 57, 45, 57, 76, 43, 43, 76,
};

auto main() -> int
{
	std::unordered_map<int, int> counter;
	// for (auto i : testData)
	// {
	// 	counter[i] += 1;
	// }
	std::ifstream inputFile{INPUT_DIR "/day1.txt"};
	if (inputFile.is_open())
	{
		std::string value;
		while (inputFile >> value)
		{
			counter[std::stoi(value)] += 1;
		}
	}

	std::vector<std::pair<int, int>> range;
	range.assign_range(counter);
	namespace r = std::ranges;
	namespace rv = std::ranges::views;
	r::sort(range, std::greater{}, &std::pair<int, int>::second);
	auto out = range
			   | rv::transform([](auto pair) -> int { return pair.first; })
			   | rv::take(3)
			   | r::to<std::vector<int>>();
	auto out2 = range
				| rv::reverse
				| rv::transform([](auto pair) -> int { return pair.first; })
				| rv::take(3)
				| r::to<std::vector<int>>();
	auto result = r::fold_left(out, 1, std::multiplies<>());
	auto result2 = r::fold_left(out2, 1, std::multiplies<>());
	std::println("Day 1 part 1: {}", result);
	std::println("Day 1 part 2: {}", result2);
}
