#include "FA.hpp"

NFA::NFA() : start_states(std::vector<int>()), accept_states(std::vector<int>()), state_transformations(std::map<std::pair<int, char>, int>()) {}

void NFA::load(const char* filename)
{
	std::ifstream f(filename);
	if (!f.is_open())
	{
		std::cout << "File not found: " << filename << std::endl;
		return;
	}

	std::string str;
	f >> str;
	// NOT USED
	// int state_count = std::stoi(str);
	f >> str;
	// NOT USED
	// int alphabet_length = std::stoi(str);

	std::getline(f, str);
	std::string tmp = "";
	for (char c : str)
	{
		if (c == ' ' && tmp != "")
		{
			start_states.push_back(std::stoi(tmp));
			tmp = "";
		}
		else
		{
			tmp = tmp + c;
		}
	}

	std::getline(f, str);
	tmp = "";
	for (char c : str)
	{
		if (c == ' ' && tmp != "")
		{
			accept_states.push_back(std::stoi(tmp));
			tmp = "";
		}
		else
		{
			tmp = tmp + c;
		}
	}

	while (!f.eof())
	{
		f >> str;
		int from_state = std::stoi(str);
		f >> str;
		char symbol = str[0];
		f >> str;
		int to_state = std::stoi(str);

		state_transformations[std::pair<int, char>(from_state, symbol)] = to_state;
	}
}

bool NFA::compute(std::string word)
{
	std::vector<int> current_states = start_states;
	std::vector<int> next_states = std::vector<int>();
	while (word.length() > 0)
	{
		std::cout << "BEB: " << word << std::endl;
		next_states.clear();
		char symbol = word[0];
		for (int state : current_states)
		{
			auto find = state_transformations.find(std::pair<int, char>(state, symbol));
			if (find != state_transformations.end() && std::find(next_states.begin(), next_states.end(), (*find).second) == next_states.end())
			{
				next_states.push_back((*find).second);
			}
		}
		current_states = next_states;
		if (word.length() == 1)
			break;
		word = word.substr(1);
	}
	for (int state : current_states)
	{
		if (std::find(accept_states.begin(), accept_states.end(), state) != accept_states.end())
			return true;
	}
	return false;
}