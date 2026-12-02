#include <iostream>
#include <array>
#include <fstream>
#include <vector>
#include <string>
#include <optional>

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

	try {
		int totalDistance{ computeCompletePath(Waypoints::way::red, content, 0) };
		std::cout << totalDistance;
		std::cin.get();
	}
	catch (std::string err) {
		std::cout << err;
	}
	

}
