#include <iostream>
#include <string>
#include <set>
#include <cctype>

using namespace std;

// Sets for classification
set<string> keywords = {"int", "float", "if", "else", "while", "for", "return", "void", "main", "string", "char", "cout", "cin"};
set<char> operators = {'+', '-', '*', '/', '=', '<', '>', '!', '&', '|'};
set<char> delimiters = {';', ',', '(', ')', '{', '}', '[', ']', '"', '\''};

bool isNumber(string s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit(c)) return false;
    return true;
}

void analyze(string code) {
    int keyCount = 0, idCount = 0, opCount = 0, delCount = 0, constCount = 0;
    string token = "";

    for (int i = 0; i < code.length(); i++) {
        char ch = code[i];

        if (isalnum(ch) || ch == '_') {
            token += ch;
        } else {
            if (!token.empty()) {
                if (keywords.count(token)) {
                    cout << "<KEYWORD, " << token << ">\n";
                    keyCount++;
                } else if (isNumber(token)) {
                    cout << "<CONSTANT, " << token << ">\n";
                    constCount++;
                } else {
                    cout << "<IDENTIFIER, " << token << ">\n";
                    idCount++;
                }
                token = "";
            }

            if (operators.count(ch)) {
                cout << "<OPERATOR, " << ch << ">\n";
                opCount++;
            } else if (delimiters.count(ch)) {
                cout << "<DELIMITER, " << ch << ">\n";
                delCount++;
            }
        }
    }

    cout << "\n--- TOKEN COUNTS ---\n";
    cout << "Keywords: " << keyCount << endl;
    cout << "Identifiers: " << idCount << endl;
    cout << "Constants: " << constCount << endl;
    cout << "Operators: " << opCount << endl;
    cout << "Delimiters: " << delCount << endl;
}

int main() {
    cout << "Enter your code (type 'END' on a new line to finish):\n";
    string line, code = "";
    while (getline(cin, line) && line != "END") {
        code += line + " ";
    }

    cout << "\n--- TOKENS ---\n";
    analyze(code);

    return 0;
}

/*
------------------------------------------------------------
LEXICAL ANALYZER THEORY
------------------------------------------------------------
A Lexical Analyzer (Scanner) is the first phase of a compiler.
It reads the source code and breaks it into small units 
called "Tokens".

------------------------------------------------------------
TEST CASE 1: SIMPLE ASSIGNMENT
------------------------------------------------------------
INPUT:
int a = 10;
END

OUTPUT:
<KEYWORD, int>
<IDENTIFIER, a>
<OPERATOR, =>
<CONSTANT, 10>
<DELIMITER, ;>

------------------------------------------------------------
TEST CASE 2: CONDITIONAL STATEMENT
------------------------------------------------------------
INPUT:
if (x < 5) { y = 2; }
END

OUTPUT:
<KEYWORD, if>
<DELIMITER, (>
<IDENTIFIER, x>
<OPERATOR, <>
<CONSTANT, 5>
<DELIMITER, )>
<DELIMITER, {>
<IDENTIFIER, y>
<OPERATOR, =>
<CONSTANT, 2>
<DELIMITER, ;>
<DELIMITER, }>

------------------------------------------------------------
TEST CASE 3: WHILE LOOP
------------------------------------------------------------
INPUT:
while (i > 0) i = i - 1;
END

OUTPUT:
<KEYWORD, while>
<DELIMITER, (>
<IDENTIFIER, i>
<OPERATOR, >>
<CONSTANT, 0>
<DELIMITER, )>
<IDENTIFIER, i>
<OPERATOR, =>
<IDENTIFIER, i>
<OPERATOR, ->
<CONSTANT, 1>
<DELIMITER, ;>
------------------------------------------------------------
*/
