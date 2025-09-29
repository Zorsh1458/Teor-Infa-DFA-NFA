#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <map>

class NFA {
	std::vector<int> start_states;
	std::vector<int> accept_states;
	std::map<std::pair<int, char>, int> state_transformations;

public:
	NFA();

	void load(const char* filename);

	bool compute(std::string word);
};