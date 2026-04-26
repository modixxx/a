#include <bits/stdc++.h>
using namespace std;

// Constant Propagation Optimization
vector<string> constant_propagation(vector<string> code) {
    unordered_map<string, string> val_map;

    for (string &line : code) {
        int pos = line.find("=");
        if (pos == string::npos) continue;

        string lhs = line.substr(0, pos);
        string rhs = line.substr(pos + 1);

        // Remove spaces to handle "x=10" or "x = 10"
        lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());
        rhs.erase(remove(rhs.begin(), rhs.end(), ' '), rhs.end());

        // Propagate constant if RHS is a known variable
        if (val_map.count(rhs)) {
            rhs = val_map[rhs];
            line = lhs + " = " + rhs;
        } else {
            // Keep original format but ensure it's stored correctly
            line = lhs + " = " + rhs;
        }

        val_map[lhs] = rhs;
    }
    return code;
}

int main() {
    int n;
    cout << "Enter number of lines: ";
    cin >> n;
    cin.ignore(); 

    vector<string> code(n);
    cout << "Enter code:\n";
    for (int i = 0; i < n; i++) {
        getline(cin, code[i]);
    }

    vector<string> optimized = constant_propagation(code);

    cout << "\nAfter Constant Propagation:\n";
    for (string s : optimized) {
        cout << s << endl;
    }

    return 0;
}

/*
------------------------------------------------------------
CONSTANT PROPAGATION (OPTIMIZATION)
------------------------------------------------------------

WHAT IS CONSTANT PROPAGATION?
It is a compiler optimization technique where the known 
value of a constant is substituted into expressions 
at compile time instead of evaluating it at runtime.

WHY USE IT?
1. Efficiency: Replaces variable lookups with direct values.
2. Discovery: Helps the compiler find 'Dead Code' (code that 
   never runs) or further simplify expressions.

------------------------------------------------------------
HOW THE CODE WORKS (STEP-BY-STEP)
1. The program uses a 'Map' (val_map) to store which 
   variable currently holds which constant value.
2. For every line (LHS = RHS):
   a. It looks at the RHS (Right Hand Side).
   b. If the RHS exists in our map, it means we know its 
      constant value! We replace the variable with that value.
   c. It then updates the map with the LHS variable so 
      future lines can use it.

------------------------------------------------------------
SAMPLE DEMO FOR LAB
------------------------------------------------------------
INPUT:
Number of lines: 3
Lines:
x = 10
y = x
z = y

LOGIC FLOW:
1. Line 1: x is 10. Map stores {x: 10}.
2. Line 2: y = x. 'x' is in map as 10. Change to y = 10.
3. Line 3: z = y. 'y' is in map as 10. Change to z = 10.

OUTPUT:
x = 10
y = 10
z = 10
------------------------------------------------------------
*/