#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <algorithm>

using namespace std;

int main() {
    vector<vector<string>> code;
    int n;

    
    cout << "Enter number of instructions: ";
    cin >> n;
    cin.ignore();

    cout << "Enter instructions (Label Opcode Op1 Op2):" << endl;
    cout << "Use '-' for empty fields (e.g., - START 0 -)" << endl;

    for (int i = 0; i < n; i++) {
        string label, opcode, op1, op2;
        cin >> label >> opcode >> op1 >> op2;
        
        if (label == "-") label = "";
        if (op1 == "-") op1 = "";
        if (op2 == "-") op2 = "";

        code.push_back({label, opcode, op1, op2});
        if (opcode == "END") break;
    }

    map<string, int> ST;
    map<string, int> LT;
    map<int, int> BT;

    vector<string> MOT = {"L", "A", "ST"};
    vector<string> POT = {"START", "USING", "END", "DC", "DS"};

    int LC = 0;

    cout << "PASS 1:\n" << endl;
    cout << left << setw(8) << "LC" << "Instruction" << endl;

    for (auto l : code) {
        string label = l[0];
        string opcode = l[1];

        if (opcode == "START") {
            LC = stoi(l[2]);
            ST[label] = LC;
        }
        else if (opcode == "USING") {
            BT[stoi(l[3])] = LC;
        }
        else if (opcode == "DC" || opcode == "DS") {
            ST[label] = LC;
            LC += 4;
        }
        else if (opcode == "END") {
            break;
        }
        else {
            if (!label.empty()) ST[label] = LC;
            LC += 4;
        }

        cout << left << setw(8) << LC << "[";
        for(int i=0; i<l.size(); i++) cout << l[i] << (i==l.size()-1 ? "" : ", ");
        cout << "]" << endl;
    }

    cout << "\nMOT:\nOpcode\tFormat" << endl;
    for (string s : MOT) cout << s << "\tRX" << endl;

    cout << "\nPOT:" << endl;
    for (string s : POT) cout << s << endl;

    cout << "\nST:\nSymbol\tAddr" << endl;
    for (auto const& x : ST) cout << x.first << "\t" << x.second << endl;

    cout << "\nBT:\nReg\tContent" << endl;
    for (auto const& x : BT) cout << x.first << "\t" << x.second << endl;

    // PASS 2
    cout << "\nPASS 2:\n" << endl;
    LC = 0;

    for (auto l : code) {
        string opcode = l[1];

        if (opcode == "START") continue;
        if (opcode == "END") break;

        if (find(MOT.begin(), MOT.end(), opcode) != MOT.end()) {
            int baseReg = 15;
            if (!BT.empty()) baseReg = BT.begin()->first;
            int baseAddr = BT[baseReg];
            int target = ST[l[3]];
            int disp = target - baseAddr;

            cout << left << setw(4) << LC << " " << setw(3) << opcode 
                 << " R" << l[2] << "," << disp << "(" << 0 << "," << baseReg << ")" << endl;
            LC += 4;
        }
        else if (opcode == "DC") {
            cout << left << setw(4) << LC << " DC F'" << l[3] << "'" << endl;
            LC += 4;
        }
        else if (opcode == "DS") {
            cout << left << setw(4) << LC << " DS " << l[2] << endl;
            LC += 4;
        }
    }

    return 0;
}

/*
------------------------------------------------------------
TWO PASS ASSEMBLER - THEORY
------------------------------------------------------------

WHAT IS A TWO PASS ASSEMBLER?
An assembler that scans the source code twice to translate it 
into machine code.

PASS 1 (Analysis Phase):
1. Purpose: To define symbols and literals and determine their 
   addresses.
2. Location Counter (LC): Keeps track of the address of the 
   current instruction.
3. Tables Created: 
   - Symbol Table (ST): Stores label names and their LC values.
   - Literal Table (LT): Stores literals used in the program.

PASS 2 (Synthesis Phase):
1. Purpose: To generate actual machine code (Object Code).
2. Displacement Calculation: 
   Displacement = Target Address - Base Register Address.
3. Base Table (BT): Used to keep track of available registers 
   and their contents (via USING directive).

TABLES USED:
- MOT (Machine Opcode Table): Lists valid opcodes (e.g., L, A).
- POT (Pseudo Opcode Table): Lists assembler directives (e.g., START, END).

------------------------------------------------------------
SAMPLE INPUTS & OUTPUTS (For Demonstration)
------------------------------------------------------------

TEST CASE 1:
Input:
9
PG1 START 0 -
- USING * 15
- L 1 FIVE
- A 1 FOUR
- ST 1 TEMP
FOUR DC F 4
FIVE DC F 5
TEMP DS 1 F
- END - -

Output Snippet (Pass 2):
0    L   R1,16(0,15)
4    A   R1,12(0,15)
8    ST  R1,20(0,15)
12   DC F'4'
16   DC F'5'
20   DS 1

TEST CASE 2:
Input:
9
PROG2 START 0 -
- USING * 12
- L 2 X
- A 2 Y
- ST 2 Z
X DC F 10
Y DC F 20
Z DS 1 F
- END - -

Output Snippet (Pass 2):
0    L   R2,12(0,12)
4    A   R2,16(0,12)
8    ST  R2,20(0,12)

TEST CASE 3:
Input:
7
MAIN START 100 -
- USING * 15
- L 3 A
- ST 3 B
A DC F 50
B DS 1 F
- END - -

Output Snippet (Pass 2):
0    L   R3,8(0,15)
4    ST  R3,12(0,15)
8    DC F'50'
12   DS 1
------------------------------------------------------------
LOGIC FLOW (DEEP EXPLANATION)
------------------------------------------------------------
1. INPUT DATA: 
   The code is stored in a 2D vector where each row is:
   {Label, Opcode, Operand1, Operand2}.

2. PASS 1 LOGIC:
   - We initialize LC = 0.
   - When we see 'START', we set LC to the value provided.
   - For every instruction, we check if there is a 'Label'. If yes,
     we save {Label: LC} in the Symbol Table (ST).
   - For 'USING', we store the Base Register (e.g., 15) and the 
     current LC in the Base Table (BT).
   - For instructions like 'L', 'A', 'DC', 'DS', we increment 
     LC by 4 (standard word size).

3. PASS 2 LOGIC:
   - We scan the code again to generate machine code.
   - For 'L', 'A', 'ST', we need to find where the data (like 'FIVE')
     is located. We look up 'FIVE' in our Symbol Table (ST).
   - We then calculate the 'Displacement' (how far the data is 
     from the base address).
     Formula: Displacement = TargetAddress - BaseAddress.
   - Finally, we print the instruction in the format: 
     LC  Opcode  Register, Displacement(Index, BaseReg).
------------------------------------------------------------
*/
