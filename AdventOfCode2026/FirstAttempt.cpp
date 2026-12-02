#include <FileReader.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <array>
#include <utility>
#include <set>
#include <optional>
std::optional < std::reference_wrapper<std::pair<int, int>>> findPair(std::vector<std::pair<int, int>>& idToCount, int v)
{
	for (auto& pair : idToCount) {
		if (pair.first == v) {
			return pair;
		}
	}
	return std::nullopt;
}

void createPair(std::vector<std::pair<int, int>>& idToCount, int v)
{
	static std::set<int> encounteredInts{}; //a bit dirty
	if (encounteredInts.contains(v)) {
		return;
	}
	std::pair newPair{ v, 0 };
	idToCount.push_back(newPair);
	encounteredInts.insert(v);

}

int main() {
	std::vector<std::string> result{ readAndSplit("samples.txt", ',') };
	std::vector<int> toInt{};
	for (auto val : result) {
		toInt.push_back(std::stoi(val));
	}
	if (toInt.size() == 0) {
		return -1;
	}
	std::vector<std::pair<int, int>> idToCount{};

	//std::reverse(toInt.begin(), toInt.end()); this could be an option

	for (auto v : toInt) {
		createPair(idToCount, v);
	}


	for (auto v : toInt) {
		auto pairOpt{ findPair(idToCount, v) };
		if (pairOpt) {
			pairOpt.value().get().second+=1;
		}
	}

	for (auto pair : idToCount) {
		std::cout << pair.first << ": " << pair.second << "\n";
	}

	//lets play it aggressive but not so safe


}