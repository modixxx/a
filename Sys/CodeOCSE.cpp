#include <bits/stdc++.h>
using namespace std;

// Common Subexpression Elimination
vector<string> common_subexpression_elimination(vector<string> code) {
    unordered_map<string, string> expr_map;
    vector<string> optimized;

    for (string line : code) {
        int pos = line.find(" = ");
        if (pos == string::npos) {
            optimized.push_back(line);
            continue;
        }

        string lhs = line.substr(0, pos);
        string rhs = line.substr(pos + 3);

        if (expr_map.count(rhs)) {
            optimized.push_back(lhs + " = " + expr_map[rhs]);
        } else {
            expr_map[rhs] = lhs;
            optimized.push_back(line);
        }
    }
    return optimized;
}

int main() {
    int n;
    cout << "Enter number of lines: ";
    cin >> n;
    cin.ignore();

    vector<string> code(n);
    cout << "Enter the code (e.g., a = b + c):\n";
    for (int i = 0; i < n; i++) {
        getline(cin, code[i]);
    }

    cout << "\nOriginal Code:\n";
    for (auto line : code)
        cout << line << endl;

    vector<string> final_code = common_subexpression_elimination(code);

    cout << "\nAfter Common Subexpression Elimination:\n";
    for (auto line : final_code)
        cout << line << endl;

    return 0;
}

/*
------------------------------------------------------------
COMMON SUBEXPRESSION ELIMINATION (CSE)
------------------------------------------------------------

WHAT IS CSE?
Common Subexpression Elimination is a compiler optimization 
technique that searches for instances of identical 
expressions that evaluate to the same value.

The compiler replaces these redundant expressions with a 
single variable that holds the computed value.

------------------------------------------------------------
WHY USE CSE?
1. Performance: Avoids redundant calculations.
2. Code Size: Reduces the number of instructions in the 
   final executable.
3. Energy Efficiency: Less CPU cycles used.

------------------------------------------------------------
HOW IT WORKS (ALGORITHM)
1. Maintain a table (map) of "Expression -> Variable Name".
2. For each line of code (LHS = RHS):
   a. Check if RHS exists in the table.
   b. If YES: Replace RHS with the stored Variable Name.
   c. If NO: Store {RHS, LHS} in the table.

------------------------------------------------------------
EXAMPLE

ORIGINAL CODE:
a = b + c
d = b + c   <-- "b + c" is repeated

OPTIMIZED CODE:
a = b + c
d = a       <-- Reused 'a' instead of re-calculating b + c

------------------------------------------------------------
SAMPLE INPUT:
4
a = b + c
d = b + c
e = a + f
g = b + c

SAMPLE OUTPUT:
After Common Subexpression Elimination:
a = b + c
d = a
e = a + f
g = a
------------------------------------------------------------
*/
