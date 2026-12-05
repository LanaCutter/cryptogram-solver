#pragma once
#ifndef CRYPTOGRAM_H
#define CRYPTOGRAM_H

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <regex>
#include <thread>
#include <mutex>
#include <algorithm>
#include <functional>
#include <iterator>
#include <set>
#include <stack>
#include <array>

using namespace std;

class Cryptogram {
private:
	string cryptogram;
	vector<string> cryptogramWords;
	vector<string> cryptogramWordPatterns;
	char cryptogramLetters[26]; 
	string patternsFile = "patterns.txt";
	string wordsFile = "data_merged_valid_words.txt";

	void setCryptogram(string cryptogram);
	void divideCryptogramIntoWords();
	void sortCryptogramWords();
	void initializeWordPatterns();
	void initializeLetters();
	ifstream openFile(string filename);
	string mapSolution(array<char, 26> solvedState);


public:
	Cryptogram(string cryptogram);
	string solve();
};

#endif