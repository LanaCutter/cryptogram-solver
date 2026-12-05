#include "header.h"
#include "cryptogram.h"

int main() {

	//createPatternsForFile("data_merged_valid_words.txt", "patterns.txt");

	
	string cryptogram = "";
	cout << "Enter a cryptogram to solve: " << endl;
	getline(cin, cryptogram);

	Cryptogram cryptogramSolver(cryptogram);
	string solution = cryptogramSolver.solve();
	cout << "Solution: " << solution << endl;
	system("pause");

	return 0;
}