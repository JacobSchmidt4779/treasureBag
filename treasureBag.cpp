// treasureBag.cpp : Defines the entry point for the application.
// 4000 units in bag

#include "treasureBag.h"
#include <vector>
#include <regex>
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

class treasure {
public:
	string name_;
	int value_;
	int weight_;

	treasure(string name, int val, int weight) : name_(name), value_(val), weight_(weight) {};
	bool less(treasure& rhs) {
		return (this->value_ / this->weight_) < (rhs.value_ / rhs.weight_);
	}

};

static vector<treasure> cave;

static void read_csv(string filePath) {
	fstream file;
	file.open(filePath);
	if (!file.is_open()) throw exception("Failed to open file");
	regex treasureFormat("([^,]*), (\\d*), (\\d*)");
	string currTreasure;
	while (getline(file, currTreasure)) {
		string tempName = regex_replace(currTreasure, treasureFormat, "$1");
		int tempVal = stoi(regex_replace(currTreasure, treasureFormat, "$2"));
		int tempWeight = stoi(regex_replace(currTreasure, treasureFormat, "$3"));
		cave.push_back(treasure(tempName, tempVal, tempWeight));
	}
}

static void sort_cave() {
	// TODO: implement sorting algo using less in treasure
}

int main()
{
	read_csv("treasureHunt.csv");
	for (treasure target : cave) {
		cout << target.name_ << " " << target.value_ << " " << target.weight_ << "\n";
	}
	return 0;
}
