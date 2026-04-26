#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <regex>

using namespace std;

int main() {
    string s;
    cout << "Enter the code string (e.g., int a = 10;):" << endl;
    getline(cin, s);
    
    // Keywords set
    set<string> ks = {"int", "float", "if", "else"};
    
    // Delimiters to split by
    string delims = " +-*/=;()";
    
    vector<string> tokens;
    string current = "";
    
    // Manual Tokenizer logic (similar to Java StringTokenizer with returnDelims=true)
    for (char c : s) {
        if (delims.find(c) != string::npos) {
            if (!current.empty()) tokens.push_back(current);
            if (c != ' ') tokens.push_back(string(1, c)); // Don't add space as a token
            current = "";
        } else {
            current += c;
        }
    }
    if (!current.empty()) tokens.push_back(current);

    int count = 0;
    for (string t : tokens) {
        count++;
        
        if (ks.count(t))
            cout << t << " : Keyword" << endl;
        else if (regex_match(t, regex("[0-9]+")))
            cout << t << " : Number" << endl;
        else if (regex_match(t, regex("[a-zA-Z]+")))
            cout << t << " : Identifier" << endl;
        else if (string("+-*/=").find(t) != string::npos)
            cout << t << " : Operator" << endl;
        else
            cout << t << " : Delimiter" << endl;
    }

    cout << "Total = " << count << endl;

    return 0;
}

/*
------------------------------------------------------------
LEXICAL ANALYZER USING TOKENIZER - THEORY
------------------------------------------------------------

WHAT IS A TOKENIZER?
A Tokenizer (also called a String Splitter) is a simpler
approach to Lexical Analysis where the input string is split
into individual tokens by specifying a set of DELIMITER
characters. The key idea is that any character in the
delimiter set acts as a separator. When the tokenizer finds
a delimiter, it treats everything before it as one token and
optionally keeps the delimiter itself as another token.
This is directly inspired by Java's StringTokenizer class
which accepts a set of delimiter characters and can return
them as individual tokens alongside the content tokens.

In C++, we replicate this behavior by manually scanning the
input string character by character. When we encounter a
delimiter character (like space, +, =, ; etc.), we first
flush the current accumulated word as a token, and then
add the delimiter itself as a separate token (if it is not
a space). Each token is then classified using a Keyword Set
lookup and Regular Expressions. This approach is simpler
than character-by-character DFA-based scanning but is
effective for well-structured inputs like simple expressions.

HOW THE CODE WORKS:
-------------------
1. The program prompts for an input string (e.g., "int a = 10 + 20;").
2. The delimiter set is: " +-multiply/=;()"
3. The code scans character by character:
   - If the character IS a delimiter:
     * Any accumulated word is saved as a token.
     * The delimiter itself (if not a space) is saved as a token.
   - If NOT a delimiter: Character is added to current word.
4. After scanning, each token is classified:
   - Check keyword set (int, float, if, else) -> Keyword
   - Regex [0-9]+   -> Number
   - Regex [a-zA-Z]+ -> Identifier
   - In "+-multiply/division=" set  -> Operator
   - Otherwise       -> Delimiter
5. Total token count is printed at the end.

------------------------------------------------------------
SAMPLE TEST CASE 1: SIMPLE ASSIGNMENT
------------------------------------------------------------
Input: "int a = 10 + 20;"

Output:
int : Keyword
a : Identifier
= : Operator
10 : Number
+ : Operator
20 : Number
; : Delimiter
Total = 7

------------------------------------------------------------
SAMPLE TEST CASE 2: CONDITION
------------------------------------------------------------
Input: "if (x == 5)"

Output:
if : Keyword
( : Delimiter
x : Identifier
= : Operator
= : Operator
5 : Number
) : Delimiter
Total = 7

------------------------------------------------------------
SAMPLE TEST CASE 3: FLOAT VARIABLE
------------------------------------------------------------
Input: "float y = x + 3;"

Output:
float : Keyword
y : Identifier
= : Operator
x : Identifier
+ : Operator
3 : Number
; : Delimiter
Total = 7

------------------------------------------------------------
*/
