#include <fstream>
#include <numeric>
#include <print>
#include <ranges>
#include <set>
#include <vector>

const std::vector<std::string> testData{
	"#######\n", //
	"#######\n", //
	"#######\n", //
	"#######\n", //
	"#######\n", //
	"#######\n", //
	"#######\n", //
};

auto main() -> int
{
	namespace rv = std::ranges::views;
	std::set<std::pair<int, int>> trees;

	std::ifstream inputFile{INPUT_DIR "/day3.txt"};
	if (inputFile.is_open())
	{
		int y{};
		std::string value;
		while (inputFile >> value)
		{
			for (const auto [v, x] : rv::zip(value, rv::iota(0)))
			{
				if (v == '#')
				{
					trees.emplace(x, y);
				}
			}
			y += 1;
		}
	}
	// for (const auto [r, y] : rv::zip(testData, rv::iota(0)))
	// {
	// 	for (const auto [v, x] : rv::zip(r, rv::iota(0)))
	// 	{
	// 		if (v == '#')
	// 		{
	// 			trees.emplace(x, y);
	// 		}
	// 	}
	// }

	int squares{0};
	int angleSquares{0};
	for (const auto tree1 : trees)
	{
		std::println("Tree at {}", tree1);
		auto onRow = trees
					 | rv::filter([&tree1](auto t) -> bool
								  { return t.second == tree1.second; });
		auto inQuad = trees
					  | rv::filter([&tree1](auto t) -> bool
								   { return t.second > tree1.second; })
					  | rv::filter([&tree1](auto t) -> bool
								   { return t.first > tree1.first; });
		for (const auto tree2 : inQuad)
		{
			std::pair delta{
				tree2.first - tree1.first,
				tree2.second - tree1.second,
			};
			std::pair inv{
				tree1.first - delta.second,
				tree1.second + delta.first,
			};
			std::pair opp{delta.first + inv.first, delta.second + inv.second};
			if (trees.contains(inv) && trees.contains(opp))
			{
				angleSquares += 1;
			}
		}
		for (const auto tree2 : onRow)
		{
			if (tree1 == tree2)
				continue;

			int s{tree2.first - tree1.first};
			if (s < 0)
				continue;

			if (trees.contains({tree1.first, tree1.second + s}))
			{
				if (trees.contains({tree2.first, tree2.second + s}))
				{
					squares += 1;
				}
			}
		}
	}
	std::println("{} grid aligned, {} angled", squares, angleSquares);
	std::println("Found {} squares", squares + angleSquares);
}
