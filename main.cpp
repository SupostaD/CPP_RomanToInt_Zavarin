#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int value(char c) {
	switch (c) {
		case 'I': return 1;
		case 'V': return 5;
		case 'X': return 10;
		case 'L': return 50;
		case 'C': return 100;
		case 'D': return 500;
		case 'M': return 1000;
	}
	return 0;
}

int romanToInt(string s) {
	int result = 0;
	for (int i = 0; i < s.length(); i++) {
		int current = value(s[i]);

		if (i + 1 < s.length() && current < value(s[i + 1])) {
			result -= current;
		} else {
			result += current;
		}
	}
	return result;
}

bool isValidRoman(string s) {
	
	if (s.length() < 1 || s.length() > 15) {
		return false;
	}

	int repeat = 1;

	for (int i = 0; i < s.length(); i++) {
		
		if (value(s[i]) == 0) {
			return false;
		}

		// checking repeats (not more than 3)
		if (i > 0 && s[i] == s[i - 1]) {
			repeat++;

			if (s[i] == 'V' || s[i] == 'L' || s[i] == 'D'){
				return false;
			}

			if (repeat > 3) {
				return false;
			}
		}
		else {
			repeat = 1;
		}

		// checking subtraction
		if (i + 1 < s.length()) {
			int curr = value(s[i]);
			int next = value(s[i + 1]);

			if (curr < next) {

				// invalid subtraction pairs
				if (s[i] == 'I' && (s[i + 1]) != 'V' && s[i + 1] != 'X')
					return false;
				if (s[i] == 'X' && (s[i + 1]) != 'L' && s[i + 1] != 'C')
					return false;
				if (s[i] == 'C' && (s[i + 1]) != 'D' && s[i + 1] != 'M')
					return false;

				if (s[i] == 'V' || s[i] == 'L' || s[i] == 'D')
					return false;

				if (i > 0 && value(s[i - 1]) < curr)
					return false;

				if (i > 0 && s[i - 1] == s[i])
					return false;

				if (i + 2 < s.length() && s[i] == s[i + 2])
					return false;
			}
		}
	}
	return true;
}

int main() {
	while (true) {
		string userInput;

		cout << "This is a Roman to decimal converter. " 
			 << "Only 'I', 'V', 'X', 'L', 'C', 'D', and 'M' are allowed.\n" 
			 << "Please, enter your Roman numeral : ";
		cin >> userInput;
		
		for (int i = 0; i < userInput.length(); i++) {
			userInput[i] = toupper(userInput[i]);
		}

		if (isValidRoman(userInput)) {
			int result = romanToInt(userInput);

			if (result < 1 || result > 3999) {
				cout    << "\nOut of allowed range (1-3999)\n\n";
			} else cout << "\nResult of conversion from " << userInput 
				        << " to decimal numbers is " << result
				        << "\n\n";
		}
		else cout << "\nInvalid input\n\n";
	}
	return 0;
}