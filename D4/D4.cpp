// D4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <set>

constexpr char WILDCARD = '?';
int countWildcards(const std::string& barcode) {
	int count{};
	for (auto c : barcode) {
		if (c == WILDCARD) {
			count++;
		}
	}
	return count;
}

//theoretically, coming here, the minimum answer will be 2
int computeMinimalInstructionCount(const std::string& code) {
	//std::vector<char> existingChars{};
	std::set<char> existingChars{};
	for (auto c : code) {
		if (c != WILDCARD) {
			existingChars.insert(c);
		}
	}
	//from there, the minimum instruction count cannot be lower than the count of distinct letters present in the word
	

	//preferrably, we'd like to exit earlier



	int instructionCount{ code.length() };
	if (code[code.length() - 1] == WILDCARD) { //if last character is a wild card, there is at least a pattern that goes from 0 to length-1 repeating but getting cut automatically
		return code.length() - 1;
	}


	return code.length();//worst case scenario
}

int main()
{


	std::vector<std::string> flawedBarcodes{};

	int instructionCount{ }; //our final answer
	for (auto& barcode : flawedBarcodes) {
		int wildCard{ countWildcards(barcode) };
		if (wildCard == barcode.length() || wildCard == barcode.length() - 1) {
			instructionCount += 1; //if all instructions (or all but 1) are wildcard, 1 letter instruction repeated 'length()' time does the job
			continue;
		}
		computeMinimalInstructionCount(barcode);
	}
	std::cout << "The minimum number of necessary instruction is ! " << instructionCount << "\n";
}
