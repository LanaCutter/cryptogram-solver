#include "header.h"

// somehow create pattern matcher.
void createPatternsForFile(string inFilename, string outFilename) {
	ifstream infile;
	infile.open(inFilename);								// Opens the file
	if (!infile) {										// Checks that the file was opened correctly
		cerr << "Error opening input file!" << endl;
		return;
	}

	ofstream outfile;
	outfile.open(outFilename, ios::out | ios::app);								// Opens the file
	if (!outfile) {										// Checks that the file was opened correctly
		cerr << "Error opening input file!" << endl;
		return;
	}

	string word;
	while (infile >> word) {
		set<char> set;
		vector<char> vector;
		string pattern = "";
		// fill the vector with letters in the set
		for (int i = 0; i < word.length(); i++) { 
			char c = word[i];
			if (isalpha(c) && (set.find(c) == set.end())) { // valid character and set does not contain the character
				set.insert(c);
				vector.push_back(c);
			}
		}
		// go through the word again and calculate its pattern from the index of the character in the vector
		for (int i = 0; i < word.length(); i++) {
			char c = word[i];
			if (isalpha(c)) {
				auto position = find(vector.begin(), vector.end(), c);
				if (position == vector.end()) cout << "Something went wrong. A character in the word didn't get added to the set/vector." << endl;
				int index = position - vector.begin();
				pattern += static_cast<char>(index + 'a');
			}
			else {
				pattern += c;
			}
		}
		outfile << pattern << '\r';
	}
	infile.close();
	outfile.close();
}