#include <iostream>
#include <array>
#include <fstream>
#include <vector>
#include <string>
#include <optional>
#include <map>
#include <algorithm>

constexpr int QUESTION_NUMBER = 2;
namespace Waypoints {
	enum way {
		red,
		orange,
		yellow,
		green,
		blue,
		violet,
		max_wp
	};
	std::array<char, way::max_wp> letters{ 'r','o','y','g','b','v' };
	std::array<way, way::max_wp> waypoints{ red,orange,yellow,green, blue, violet };

	int distanceTo(way current, way next) {

		int dist = (static_cast<int>(next) - static_cast<int>(current)) % max_wp;
		if (dist == 0) {
			return max_wp;
		}
		if (dist < 0) {
			return dist + max_wp; //why on earth would anyone expect a modulus operator to work as math defines it
		}
		return dist;

	}

	std::optional<way> getFromChar(char c) {
		for (size_t i = 0; i < letters.size(); i++) {
			if (letters[i] == c) {
				return waypoints[i];
			}
		}
		return std::nullopt;
	}
	char getFromWaypoint(way w) {
		return letters[w];
	}
}

int computeCompletePath(Waypoints::way startPoint, const std::string& content, int startIndex) {
	int distance{ 0 };
	Waypoints::way currentPosition{ startPoint };
	for (size_t i = startIndex; i < content.length(); i++) {
		char c{ content[i] };
		std::optional<Waypoints::way> next{ Waypoints::getFromChar(c) };
		if (!next) {
			throw "Invalid waypoint " + c;
		}
		int increment{ Waypoints::distanceTo(currentPosition, next.value()) };
		distance += increment;
		currentPosition = next.value();
	}

	return distance;
}

void appendWaypointNTime(std::string& path, int n, Waypoints::way w) {
	for (size_t i = 0; i < n; i++) {
		path += Waypoints::getFromWaypoint(w);
	}
}

int main()
{
	std::ifstream file{ "real_input.txt" };
	std::string tmp{};
	std::string content{};

	while (std::getline(file, tmp)) {
		content.append(tmp);
	}
	//char c = content[0];
	//std::optional<Waypoints::way> startPoint{ Waypoints::getFromChar(c) };
	//if (!startPoint) {
	//	std::cout << "Something went wrong, the start point could not be found : " << c;
	//	return 1;
	//}
	if (content.size() == 0) {
		std::cout << "Could not properly read file. Double check filename and try again";
		return 1;
	}

	if (QUESTION_NUMBER == 1) {
		try {
			int totalDistance{ computeCompletePath(Waypoints::way::red, content, 0) };
			std::cout << totalDistance;
			std::cin.get();
		}
		catch (std::string err) {
			std::cout << err;
		}
	}



	//the idea for the second part of the problem is the following : 
	//count each occurence of each letter
	//given that we start on R waypoint, to maximize distance, we should use the same waypoint as much as possible
	//then when we exhaust all of the use of said letter, we should move back, given that the longest path from any waypoint Wn
	//is to go from Wn, to Wn, then to Wn-1, Wn-2 and so on.

	//Step 1 : count
	std::map<Waypoints::way, int> occurencePerWaypoint{};
	for (size_t i = 0; i < content.size(); i++) {
		auto w = Waypoints::getFromChar(content[i]);
		if (!w) {
			throw "invalid input";
		}
		auto it{ occurencePerWaypoint.find(w.value()) };
		if (it != occurencePerWaypoint.end()) {
			it->second++;
		}
		else {
			occurencePerWaypoint.insert({ w.value(), 1 });
		}
	}

	//Step 2 : sort by key edit: nvm map is providing that by default

	//Step 3 (dumb version) : write the string , then pass it to computeCompletePath
	std::string maximizedPath{};
	//3.1 start from 0

	auto it = occurencePerWaypoint.find(Waypoints::waypoints[0]);
	if (it != occurencePerWaypoint.end()) {
		appendWaypointNTime(maximizedPath, it->second, it->first);
	}

	for (size_t y = Waypoints::violet; y > 0; y--) {
		auto currEntry{ occurencePerWaypoint[Waypoints::waypoints[y]] };
		appendWaypointNTime(maximizedPath, currEntry, Waypoints::waypoints[y]);
	}

	try {
		int maximized{ computeCompletePath(Waypoints::way::red, maximizedPath, 0) };
		std::cout << "Maximized path length is " << maximized << '\n';
		std::cout << "Maximized path is : " << maximizedPath;
		std::cin.get();
	}
	catch (std::string err) {
		std::cout << err;
	}

	//Step3 (smart version) : compute distance from the map directly -> could be done in one equation

}
