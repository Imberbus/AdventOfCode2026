// D3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <set>
#include <cmath>
#include <tuple>
#include <map>
#include <cassert>
#include <array>
#include <algorithm>

constexpr char GROUND{ '.' };
constexpr char TREE{ '#' };
using Coord = std::pair<int, int>;

constexpr inline bool isTree(char c) {
	return c == TREE;
}

int distance(const Coord& a, const Coord& b) {
	return
		static_cast<int>(std::sqrt(
			std::pow(b.first - a.first, 2) +
			std::pow(b.second - a.second, 2)
		));
}

double distanceDouble(const Coord& a, const Coord& b) {
	return std::sqrt(
		std::pow(b.first - a.first, 2) +
		std::pow(b.second - a.second, 2)
	);
}

bool areEquidistant(const Coord& a, const Coord& b, const Coord& c) {
	return distanceDouble(a, b) == distanceDouble(a, c);
}

class Square {
private:
	Coord m_firstPoint;
	Coord m_secondPoint;
	Coord m_thirdPoint;
	Coord m_fourthPoint;
	double m_sideLength;

public:
	Square(const Coord& pos, const Coord& pos2, const Coord& pos3, const Coord& pos4, double sideLength) : m_firstPoint{ pos }, m_secondPoint{ pos2 }, m_thirdPoint{ pos3 }, m_fourthPoint{ pos4 }, m_sideLength{ sideLength } {

	}

	const Coord& getPoint() const {
		return m_firstPoint;
	}

	const Coord& getPoint2() const {
		return m_secondPoint;
	}


	const Coord& getPoint3() const {
		return m_thirdPoint;
	}

	const Coord& getPoint4() const {
		return m_fourthPoint;
	}

	const double getSideLength() const {
		return m_sideLength;
	}
};

struct SquareComparator {
	bool operator() (const Square& first, const Square& other) const
	{
		return std::make_tuple(first.getPoint().first, first.getPoint().second,
			first.getPoint2().first, first.getPoint2().second,
			first.getPoint3().first, first.getPoint3().second,
			first.getPoint4().first, first.getPoint4().second,
			first.getSideLength()) < std::make_tuple(other.getPoint().first, other.getPoint().second,
				other.getPoint2().first, other.getPoint2().second,
				other.getPoint3().first, other.getPoint3().second,
				other.getPoint4().first, other.getPoint4().second,
				other.getSideLength());
	}
};

bool isPerpendicular(const Coord& p1, const Coord& p2, const Coord& p3) {
	Coord p1p2{ p2.first - p1.first, p2.second - p1.second };
	Coord p1p3{ p3.first - p1.first, p3.second - p1.second };
	int scalar = (p1p3.first * p1p2.first) + (p1p3.second * p1p2.second);
	if (scalar == 0) {
		return true;
	}
	return false;
}

void isSquare2(const Coord& p1, const Coord& p2, const Coord& p3, double sideLength, const std::map<double, std::vector<Coord>>& treesByDistance, std::set<Square, SquareComparator>& squares) {

	if (!isPerpendicular(p1, p2, p3)) {
		return;
	}

	double distanceOf4th{ std::sqrt(std::pow(sideLength, 2) + std::pow(sideLength, 2)) }; //pythagora theorem
	auto it{ treesByDistance.find(distanceOf4th) };
	if (it == treesByDistance.end()) {
		return; //no trees at search theoretical distance
	}

	auto& possibleTrees{ it->second };
	for (const Coord& tree : possibleTrees) {
		//if (isPerpendicular(p2, tree, p3)) {//somehow its fucked up
		if (areEquidistant(tree, p2, p3)) {
			//return true;
			squares.insert({ p1, p2, p3, tree, sideLength });
		}
	}
	return;
}

void getSquaresQ2(const std::vector<Coord>& treePosList, std::set<Square, SquareComparator>& squares) {
	//step 1 compute distances and store em in a map
	int squareCount{};
	for (size_t i = 0; i < treePosList.size(); i++) {
		std::map<double, std::vector<Coord>> posByDistanceFromTree{};
		Coord currentTree{ treePosList[i] };
		for (size_t y = i + 1; y < treePosList.size(); y++) {
			double d{ distanceDouble(currentTree, treePosList[y]) };
			auto it{ posByDistanceFromTree.find(d) };
			if (it == posByDistanceFromTree.end()) {
				posByDistanceFromTree.insert({ d,  { treePosList[y] } });
			}
			else {
				it->second.push_back(treePosList[y]);
			}
		}

		for (auto& entry : posByDistanceFromTree) {
			if (entry.second.size() < 2) { //with only 1 equidistant tree, it cant form a square, move on
				continue;
			}

			for (size_t i = 0; i < entry.second.size() - 1; i++) {
				for (size_t y = i + 1; y < entry.second.size(); y++) {
					isSquare2(currentTree, entry.second[i], entry.second[y], entry.first, posByDistanceFromTree, squares);
				}
			}

		}
	}
}

Coord rotateBy90Clockwise(const Coord& v) {
	return {-v.second, v.first};
}

bool treeExists(const Coord& t, const std::vector<Coord>& treePosList) {
	for (const Coord& tree : treePosList) {
		if (tree == t) {
			return true;
		}
	}
	return false;
}

inline bool isInvalid(const Coord& c, size_t xAxis, size_t yAxis) {
	return c.first < 0 || c.second < 0 || c.first > xAxis-1 || c.second > yAxis-1;
}

int countSquareV2(const std::vector<Coord>& treePosList, size_t xAxis, size_t yAxis) {
	int squareCount{};
	std::set<Square, SquareComparator> dbg{};
	for (size_t i = 0; i < treePosList.size(); i++) {
		auto& tree{ treePosList[i] };
		for (size_t y = i + 1; y < treePosList.size(); y++) {
			auto& otherTree{ treePosList[y] };

			Coord vec{otherTree.first - tree.first, otherTree.second - tree.second};
			Coord rotateVec{ rotateBy90Clockwise(vec)}; //all the same as rotating by 90°
			
			Coord targetCoord{ otherTree.first + rotateVec.first, otherTree.second + rotateVec.second };
			//grid coordinate cannot be negative
			if (isInvalid(targetCoord, xAxis, yAxis)) {
				continue;
			}

			Coord secondRotation{rotateBy90Clockwise(rotateVec)};//rotate another time
			Coord targetCoord2{ targetCoord.first + secondRotation.first, targetCoord.second + secondRotation.second };
			if (isInvalid(targetCoord2, xAxis, yAxis)) {
				continue;
			}

			if (treeExists(targetCoord, treePosList) && treeExists(targetCoord2, treePosList)) {
				std::array<Coord, 4> points {tree, otherTree, targetCoord, targetCoord2};
				std::sort(points.begin(), points.end());
				dbg.insert({ points[0], points[1], points[2], points[3], distanceDouble(tree,otherTree)});
			}

		}
	}
	return static_cast<int>(dbg.size()) ;
}

int main()
{
	std::ifstream file{ "real_input.txt" };
	std::string tmp{};
	std::vector<std::string> grid{};
	std::vector<Coord> treePosList{};
	std::set<Square, SquareComparator> squares{};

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
			if (isTree(grid[y][x])) {
				treePosList.push_back({ x,y });
			}
		}
	}
	//getSquaresQ2(treePosList, squares);

	int squareCount{ countSquareV2(treePosList, xAxis, yAxis) };


	std::cout << "Found " << squareCount << " squares on the map !\n";
	return 0;
}