#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>
#include <iomanip>

using namespace std;

// Helper function to split string by delimiter
vector<string> split(string s, char del) {
    vector<string> res;
    stringstream ss(s);
    string token;
    while (getline(ss, token, del)) {
        res.push_back(token);
    }
    return res;
}

// Function to replace all occurrences of a substring
string replaceAll(string str, const string& from, const string& to) {
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

int main() {
    vector<string> code;
    int n;

  

    cout << "Enter number of lines: ";
    cin >> n;
    cin.ignore();

    cout << "Enter assembly code line by line:" << endl;
    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);
        code.push_back(line);
    }

    vector<string> MDT;
    map<int, string> MNT;
    map<string, int> ALA;

    int mdtp = 0, mntIndex = 1;

    cout << "PASS 1:\n" << endl;

    for (int i = 0; i < code.size(); i++) {
        if (code[i] == "MACRO") {
            string header = code[++i];
            
            // Parse name and params from "NAME &P1,&P2"
            int spacePos = header.find(' ');
            string name = header.substr(0, spacePos);
            string paramsStr = header.substr(spacePos + 1);
            vector<string> params = split(paramsStr, ',');

            MNT[mntIndex++] = name + "\t" + to_string(mdtp);

            for (int j = 0; j < params.size(); j++) {
                ALA[params[j]] = j + 1;
            }

            MDT.push_back(header);
            while (code[++i] != "MEND") {
                MDT.push_back(code[i]);
            }
            MDT.push_back("MEND");
            mdtp = MDT.size();
        }
    }

    // PRINT TABLES
    cout << "MNT:\nIdx   Name       MDT Idx" << endl;
    for (auto const& x : MNT) {
        vector<string> parts = split(x.second, '\t');
        cout << left << setw(5) << x.first << setw(10) << parts[0] << setw(10) << parts[1] << endl;
    }

    cout << "\nALA (Formal):\nIdx   Argument" << endl;
    for (auto const& x : ALA) cout << left << setw(5) << x.second << setw(10) << x.first << endl;

    cout << "\nMDT:\nIdx   Definition" << endl;
    for (int i = 0; i < MDT.size(); i++) cout << left << setw(5) << i << setw(20) << MDT[i] << endl;

    // PASS 2
    cout << "\nPASS 2:\n" << endl;

    bool inMacro = false;
    for (string line : code) {
        if (line == "MACRO") { inMacro = true; continue; }
        if (line == "MEND") { inMacro = false; continue; }
        if (inMacro) continue;

        if (line.find(' ') != string::npos) {
            string name = line.substr(0, line.find(' '));

            for (auto const& x : MNT) {
                if (x.second.find(name) == 0) {
                    string actualStr = line.substr(line.find(' ') + 1);
                    vector<string> actual = split(actualStr, ',');

                    map<int, string> ALA2;
                    for (int i = 0; i < actual.size(); i++) ALA2[i + 1] = actual[i];

                    cout << "ALA (Actual):\nIdx   Value" << endl;
                    for (auto const& a : ALA2) cout << left << setw(5) << a.first << setw(10) << a.second << endl;

                    int ptr = stoi(split(x.second, '\t')[1]);
                    cout << "\nExpanded Code:" << endl;
                    ptr++; // skip header in MDT
                    while (MDT[ptr] != "MEND") {
                        string exp = MDT[ptr];
                        for (auto const& formal : ALA) {
                            exp = replaceAll(exp, formal.first, ALA2[formal.second]);
                        }
                        cout << exp << endl;
                        ptr++;
                    }
                    cout << endl;
                }
            }
        }
    }

    return 0;
}

/*
------------------------------------------------------------
TWO PASS MACRO PROCESSOR - THEORY
------------------------------------------------------------
A Macro is a sequence of instructions identified by a name. 
When the name is used, it is replaced by the instructions.

PASS 1:
- Scans macro definitions.
- Fills MNT (Macro Name Table) with names and MDT pointers.
- Fills MDT (Macro Definition Table) with the actual code.
- Fills ALA (Argument List Array) with formal parameters (&ARG1).

PASS 2:
- Scans for macro calls (like 'INCR FIVE,FOUR').
- Maps Actual Arguments (FIVE, FOUR) to Formal Arguments (&ARG1, &ARG2).
- Expands the macro by fetching instructions from MDT and 
  replacing parameters.

------------------------------------------------------------
SAMPLE INPUTS & OUTPUTS
------------------------------------------------------------
INPUT:
8
MACRO
INCR &ARG1,&ARG2
L 1,&ARG1
A 1,&ARG2
MEND
START
INCR FIVE,FOUR
END

OUTPUT (EXPANDED):
L 1,FIVE
A 1,FOUR

TEST CASE 2 (Multiple Arguments):
INPUT:
7
MACRO
ADDM &A,&B,&C
L 1,&A
A 1,&B
ST 1,&C
MEND
ADDM X,Y,Z

OUTPUT:
L 1,X
A 1,Y
ST 1,Z
------------------------------------------------------------
LOGIC FLOW (DEEP EXPLANATION)
------------------------------------------------------------
1. TABLE MANAGEMENT:
   - MNT: Key = Name, Value = Pointer to the first line in MDT.
   - MDT: Stores instructions exactly as defined but with &ARG.
   - ALA: Maps &ARG to its index (1, 2, 3...) for quick replacement.

2. EXPANSION PROCESS:
   - When 'INCR FIVE,FOUR' is found:
   - 'INCR' is looked up in MNT to get the pointer.
   - 'FIVE' and 'FOUR' are stored in a temporary 'Actual ALA'.
   - We read from MDT and for every '&ARG', we find its index 
     and replace it with the corresponding 'Actual' value.
------------------------------------------------------------
*/
