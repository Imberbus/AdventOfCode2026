#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

int main()
{
    std::ifstream file{ "real_input.txt" };
    std::string content{};
    std::vector<std::string> fileContent{};

    std::map<std::string, int> countById{};
    while (std::getline(file, content)) {
        //begin by searching in the map if the key already exists
        auto it{ countById.find(content) };
        if (it != countById.end()) {
            //if it exists increment it
            it->second += 1;
        }
        else {
            //otherwise insert
            countById.insert({ std::string{ content }, 1 });
        }
    }
    std::vector<std::pair<int, std::string>> yes{};

    for (auto v : countById) {
        yes.push_back({ v.second, v.first });
    }

    std::sort(yes.begin(), yes.end());

    int result{ 1 };
    //now we fetch the last 3 elements of the collection for Q1
    //for (size_t i = yes.size() - 1; i > yes.size() - 4; i--) {
    //    std::cout << yes[i].second << " has " <<  yes[i].first << "occurence \n";
    //    result = std::stoi(yes[i].second);
    //    std::cout << "Current result set " << result << '\n';
    //}

    //Fetch the first 3 elements for Q2
    for (size_t i = 0; i < 3; i++) {
        std::cout << yes[i].second << " has " << yes[i].first << "occurence \n";
        result = std::stoi(yes[i].second);
        std::cout << "Current result set " << result << '\n';
    }
}