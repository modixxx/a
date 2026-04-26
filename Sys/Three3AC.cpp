#include <bits/stdc++.h>
using namespace std;

// precedence function
int precedence(char op) {
    if(op == '*' || op == '/') return 2;
    if(op == '+' || op == '-') return 1;
    return 0;
}

// process operation
void process(stack<string> &values, char op,
             vector<string> &tac,
             vector<vector<string>> &quad,
             vector<vector<string>> &triple,
             int &tempCount) {

    string b = values.top(); values.pop();
    string a = values.top(); values.pop();

    string temp = "t" + to_string(tempCount++);

    // TAC
    tac.push_back(temp + " = " + a + " " + op + " " + b);

    // Quadruple
    quad.push_back({string(1, op), a, b, temp});

    // Triple
    triple.push_back({string(1, op), a, b});

    values.push(temp);
}

int main() {
    string input;
    cout << "Enter expression (e.g., a = b+c*d): ";
    getline(cin, input);

    // Remove semicolon if present
    if(!input.empty() && input.back() == ';') input.pop_back();

    int eqPos = input.find('=');
    if(eqPos == string::npos) {
        cout << "Invalid Input! Use format: lhs = rhs" << endl;
        return 0;
    }

    string lhs = input.substr(0, eqPos);
    string expr = input.substr(eqPos + 1);

    // Clean up spaces
    lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());
    expr.erase(remove(expr.begin(), expr.end(), ' '), expr.end());

    stack<string> values;
    stack<char> ops;

    vector<string> tac;
    vector<vector<string>> quad;
    vector<vector<string>> triple;

    int tempCount = 1;

    // parse expression
    for(int i = 0; i < expr.size(); i++) {
        if(isalnum(expr[i])) {
            values.push(string(1, expr[i]));
        } else {
            while(!ops.empty() && precedence(ops.top()) >= precedence(expr[i])) {
                process(values, ops.top(), tac, quad, triple, tempCount);
                ops.pop();
            }
            ops.push(expr[i]);
        }
    }

    // remaining operations
    while(!ops.empty()) {
        process(values, ops.top(), tac, quad, triple, tempCount);
        ops.pop();
    }

    string final = values.top();

    // final assignment
    tac.push_back(lhs + " = " + final);
    quad.push_back({"=", final, "-", lhs});
    triple.push_back({"=", final, lhs});

    // output
    cout << "\nThree Address Code:\n";
    for(auto &x : tac) cout << x << endl;

    cout << "\nQuadruple Form:\n";
    cout << "op   arg1  arg2  result\n";
    for(auto &q : quad)
        cout << q[0] << "    " << q[1] << "     " << q[2] << "     " << q[3] << endl;

    cout << "\nTriple Form:\n";
    cout << "Index  op    arg1  arg2\n";
    for(int i = 0; i < triple.size(); i++)
        cout << i << "      " << triple[i][0] << "     "
             << triple[i][1] << "     " << triple[i][2] << endl;

    return 0;
}

/*
------------------------------------------------------------
INTERMEDIATE CODE GENERATION (ICG) - THEORY
------------------------------------------------------------

WHAT IS THREE ADDRESS CODE (TAC)?
TAC is an intermediate representation used by compilers. Each 
instruction has at most three operands (two for input, one 
for result). It is a middle ground between high-level 
source code and low-level machine code.

GENERAL FORM: A = B op C

WHY USE TAC?
1. Machine Independence: It doesn't depend on any specific CPU.
2. Optimization: It's easier for the compiler to optimize code 
   (like CSE or Dead Code Elimination) in this format.

REPRESENTATION STYLES:
1. QUADRUPLES: Uses 4 fields (op, arg1, arg2, result). 
   The 'result' is a temporary variable name (like t1, t2).
2. TRIPLES: Uses 3 fields (op, arg1, arg2). It does NOT 
   create temporary names. Instead, it refers to the 
   result of a previous operation by its index number.

------------------------------------------------------------
NOTE: This version is robust and handles spaces/semicolons.
------------------------------------------------------------

SAMPLE TEST CASES
------------------------------------------------------------

TEST CASE 1: a = b+c*d
- Output:
Three Address Code:
t1 = c * d
t2 = b + t1
a = t2

------------------------------------------------------------

TEST CASE 2: x = y-z/w
- Output:
Three Address Code:
t1 = z / w
t2 = y - t1
x = t2

------------------------------------------------------------

TEST CASE 3: p = q*r+s
- Output:
Three Address Code:
t1 = q * r
t2 = t1 + s
p = t2

------------------------------------------------------------
*/
