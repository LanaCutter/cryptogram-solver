#include "cryptogram.h"

Cryptogram::Cryptogram(string cryptogram) {
	this->setCryptogram(cryptogram); // initialize cryptogram string

	divideCryptogramIntoWords(); // initialize words
	sortCryptogramWords();
	initializeWordPatterns();

	initializeLetters(); // initialize letters
}

void Cryptogram::setCryptogram(string cryptogram) {
	transform(cryptogram.begin(), cryptogram.end(), cryptogram.begin(), ::tolower);
	this->cryptogram = cryptogram;
}

void Cryptogram::divideCryptogramIntoWords() {
	string word = "";
	for (int i = 0; i < this->cryptogram.length(); i++) {
		char c = this->cryptogram[i];
		if (isalpha(c) || c == '\'') {
			word += c;
		}
		else if (c == ' ' || c == '-') { // end of the word.
			if (word.length() > 0) this->cryptogramWords.push_back(word); // don't add empty words
			word = "";
		} // no else. ignore all other letters.
	}
	if (word.length() > 0) {
		this->cryptogramWords.push_back(word); // don't add empty words
	}
}

void Cryptogram::sortCryptogramWords() {
	sort(this->cryptogramWords.begin(), this->cryptogramWords.end(),
		[](const string& a, const string& b) {
			return a.size() > b.size();
		});
}

void Cryptogram::initializeWordPatterns() {
	for(string word : this->cryptogramWords) {
		set<char> set;
		vector<char> vector;
		string pattern = "\r";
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
		pattern += '\r';
		this->cryptogramWordPatterns.push_back(pattern);
	}
}

void Cryptogram::initializeLetters() {
	// first make them blank
	for (int i = 0; i < 26; i++) {
		this->cryptogramLetters[i] = '-';
	}
	// then fill array 0 (letters from cryptogram) with the letters
	for (int i = 0; i < cryptogram.length(); i++) {
		char c = cryptogram[i];
		if (isalpha(c)) {
			int index = c - 'a';
			this->cryptogramLetters[index] = c;
		}
	}
}

ifstream Cryptogram::openFile(string filename) {
	ifstream infile;
	infile.open(filename);								// Opens the file
	if (!infile) {										// Checks that the file was opened correctly
		cerr << "Error opening input file!" << endl;
	}
	return infile;
}

string Cryptogram::solve() {
	stack<array<char,26>> stateTracker;
	stack<size_t> posTracker;
	array<char, 26> initialState;
	stack<set<char>> foundLettersSet;
	initialState.fill('-');
	stateTracker.push(initialState);
	posTracker.push(0);
	foundLettersSet.emplace(set<char>()); // empty set

	ifstream inPatterns = openFile(this->patternsFile);
	ifstream inWords = openFile(this->wordsFile);
	string patterns((istreambuf_iterator<char>(inPatterns)), istreambuf_iterator<char>());

	while (stateTracker.size()-1 < this->cryptogramWords.size()) { // to account for the first state that is pushed
		bool wordFound = false;
		auto searchPosition = patterns.begin() + posTracker.top();
		auto searcher = boyer_moore_searcher(this->cryptogramWordPatterns.at(stateTracker.size()-1).begin(), this->cryptogramWordPatterns.at(stateTracker.size()-1).end());
		string word = "";

		while (searchPosition != patterns.end()) {
			searchPosition = search(searchPosition, patterns.end(), searcher);
			if (searchPosition == patterns.end()) {
				break;
			}
			// get word corresponding to that pattern
			streampos pos = distance(patterns.begin(), searchPosition);
			bool validWord = true;
			inWords.seekg(pos);
			inWords >> word;

			// check that the word works with all found letters
			if (word.length() != this->cryptogramWords.at(stateTracker.size()-1).length()) {
				cout << "Something went wrong. The pattern searcher returned a word of a different length than what we are looking for." << endl;
				break;
			}
			string cryptogramWord = this->cryptogramWords.at(stateTracker.size() - 1);
			if(!stateTracker.empty()) { // if empty then no letters to compare to
				for (int i = 0; i < word.length(); i++) { // also the same as the cryptogram word length
					// cryptogram word letters
					char c = cryptogramWord[i]; // a character in the cryptogram word
					if (!isalpha(c)) {
						continue;
					}
					int index = c - 'a'; // subtract 'a' to get the index
					char match = stateTracker.top()[index]; // get the parallel index of the letter matches
					// If the letter is already in the set of found letters
					if ((match != '-' && (match != word[i])) || (match == '-' && (foundLettersSet.top().find(word[i]) != foundLettersSet.top().end()))) { // if a match exists and is not equal to the character
						validWord = false;
						break;
					}
				}
			}
			if (validWord) {
				cout << "Word match: " << cryptogramWord << " " << word << endl;
				array<char, 26> newState;
				set<char> newSet;
				newState = stateTracker.top();
				newSet = foundLettersSet.top();

				for (int i = 0; i < word.length(); i++) { // also the same as the cryptogram word length
					// cryptogram word letters
					char c = this->cryptogramWords.at(stateTracker.size()-1)[i]; // a character in the cryptogram word
					if (!isalpha(c)) {
						continue;
					}
					int index = c - 'a'; // subtract 'a' to get the index
					newState[index] = word[i];
					newSet.insert(word[i]);
				}

				stateTracker.push(newState);
				posTracker.top() = distance(patterns.begin(), searchPosition) + word.length(); // upon return start searching where this word left off
				posTracker.push(0); // next word starts searching at 0
				foundLettersSet.push(newSet);
				wordFound = true;
				break;
			}
			searchPosition += word.size();
		}
		
		if (!wordFound) {
			if (stateTracker.empty()) {
				cout << "Cryptogram unsolvable." << endl;
				break;
			}
			stateTracker.pop();
			posTracker.pop();
			foundLettersSet.pop();
		}
	}
	inPatterns.close();
	inWords.close();
	if (!stateTracker.empty()) {
		cout << "Final State: ";
		for (int i = 0; i < 26; i++) {
			cout << stateTracker.top()[i];
		}
		cout << endl;
		return mapSolution(stateTracker.top());
	}
	return "";
}

string Cryptogram::mapSolution(array<char, 26> solvedState) {
	string result = "";
	for (int i = 0; i < this->cryptogram.length(); i++) {
		if (isalpha(this->cryptogram[i])) {
			int index = this->cryptogram[i] - 'a';
			result += solvedState[index]; // the corresponding entry in the foundLetters
		}
		else {
			result += this->cryptogram[i]; // keep all non-alphabetical characters the same
		}
	}
	return result;
}

// Thoughts on solving cryptogram:
// stack to track state (array of 26 found letters)
// create initial state(no assigned letters) and push to stack
// while (stack.size < words.size)
	// for(all patterns in file for the word at index stack.size) alternatively while(boyer moore search in patterns file does not return end())
		// get word corresponding to that pattern
		// check that the word works with all found letters
		// if so, 
			// make a state which is stack.top + all new found letters, 
			// stack.push
			// break 
	// }
	// if(all patterns found) {
		// if(stack.empty) { 
			// cout << "Cryptogram unsolvable"	
			// break;
		// else
			// index-- (backtrack)
			// stack.pop() go back to previous state
	// }
// }