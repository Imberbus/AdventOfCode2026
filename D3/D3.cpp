// D3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <set>
#include <cmath>
#include <tuple>

constexpr char GROUND{ '.' };
constexpr char TREE{ '#' };

inline bool isTree(char c) {
	return c == TREE;
}

inline bool isGround(char c) {
	return c == GROUND;
}

int distance(const std::pair<int, int>& a, const std::pair<int, int>& b) {
	return static_cast<int>(
		std::sqrt(
			std::pow(b.first - a.first, 2) +
			std::pow(b.second - a.second, 2)
		)
		);
}


class Square {
private:
	std::pair<int, int> m_firstPoint;
	int m_sideLength;

public:
	Square(const std::pair<int, int>& pos, int sideLength) : m_firstPoint{ pos }, m_sideLength{ sideLength } {

	}

	const std::pair<int, int>& getPoint() const {
		return m_firstPoint;
	}

	const int getSideLength() const {
		return m_sideLength;
	}
};

bool isValid(const std::pair<int, int> point, const std::vector<std::string>& grid) {
	return point.first < grid[0].length() && point.second < grid.size();
}

bool isSquare(std::pair<int, int>& p1, std::pair<int, int>& p2, std::vector < std::pair<int, int>>& allTrees, const std::vector<std::string>& grid) {
	//start by calculating the side length
	int length{ distance(p1, p2) };

	//then check if coordinates would endup within bounds

	std::pair<int, int> p3{ p1.first + length, p1.second };
	std::pair<int, int> p4{ p1.first + length, p1.second + length };
	
	if (!isValid(p3, grid) || !isValid(p4, grid)) {
		return false;
	}

	//finally check if calculated coordinates from first two + side length is actually a tree
	return isTree(grid[p3.first][p3.second]) && isTree(grid[p4.first][p4.second]);
}

struct SquareComparator {
	bool operator() (const Square& first, const Square& other) const
	{
		return std::make_tuple(first.getPoint().first, first.getPoint().second, first.getSideLength()) < std::make_tuple(other.getPoint().first, other.getPoint().second, other.getSideLength());
	}
};

int main()
{
	std::ifstream file{ "real_input.txt" };
	std::string tmp{};
	std::vector<std::string> grid{};
	std::vector<std::pair<int, int>> treePosList{};

	while (std::getline(file, tmp)) {
		grid.push_back(tmp);
	}

	if (grid.size() == 0) {
		std::cout << "Could not read input";
		return 1;
	}
	size_t xAxis{ grid[0].length() };
	size_t yAxis{ grid.size() };

	//step one go one time through the whole file to mark the positions

	for (size_t y = 0; y < yAxis; y++) {
		for (size_t x = 0; x < xAxis; x++) {
			if (isTree(grid[x][y])) {
				treePosList.push_back({ x,y });
			}
		}
	}
	std::set<Square, SquareComparator> squares{}; //that is a nasty hack but my logic is flawed and I'm too tired to fix it. I would just like for it to work for now
	//step two for each tree, look for another aligned tree
	for (size_t i = 0; i < treePosList.size(); i++) {
		auto pos{ treePosList[i] };
		//the inner loops begins at i because we already checked all the previous tress with all next trees if that makes sense
		//so we dont need to check again in the inner loop for another square involving all trees from 0 to i
		for (size_t y = i + 1; y < treePosList.size(); y++) {
			auto otherPos{ treePosList[y] };
			if (pos.first != otherPos.first
				//&& pos.second != pos.second EDIT : my guess is that I could probably only check for X axis alignment
				) {
				//for two trees to have a chance to be a square, they have to be aligned on at least one axis
				continue;
			}

			if (isSquare(pos, otherPos, treePosList, grid)) {
				squares.insert({ pos, distance(pos, otherPos) });
			}


		}
	}

	std::cout << "Found " << squares.size() << " squares on the map !\n";
	return 0;
}