#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cout << "Enter number of lines: ";
    cin >> n;
    cin.ignore();

    cout << "Enter code (e.g., a = 2 + 3):\n";
    while (n--) {
        string s;
        getline(cin, s);

        int eq = s.find("=");
        string lhs = s.substr(0, eq);
        string rhs = s.substr(eq + 1);

        stringstream ss(rhs);
        int val1, val2;
        char op;

        if (ss >> val1 >> op >> val2) {
            int res;
            if (op == '+') res = val1 + val2;
            else if (op == '-') res = val1 - val2;
            else if (op == '*') res = val1 * val2;
            else if (op == '/') res = val1 / val2;

            cout << lhs << "= " << res << " (Folded)" << endl;
        } else {
            cout << s << " (No constants to fold)" << endl;
        }
    }

    return 0;
}

/*
------------------------------------------------------------
CONSTANT FOLDING (OPTIMIZATION)
------------------------------------------------------------

WHAT IS IT?
Constant folding is the process of evaluating expressions 
with constant operands at compile time rather than at 
runtime.

EXAMPLE:
Instead of: x = 2 + 3
The compiler does: x = 5

BENEFITS:
1. Faster execution: The calculation is already done.
2. Smaller code: Less instructions needed.

------------------------------------------------------------
SAMPLE DEMO
------------------------------------------------------------
INPUT:
1
a = 10 + 20

OUTPUT:
a = 30 (Folded)
------------------------------------------------------------
*/
