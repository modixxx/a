
#include <bits/stdc++.h>
using namespace std;

string rem(string rhs, char nt)
{
    vector<string> alp, bet;
    string cur = "", res = "";

    // Separate alpha and beta productions
    for (int i = 0; i < rhs.size(); i++)
    {
        if (rhs[i] != '|')
            cur += rhs[i];
        else
        {
            if (cur[0] == nt)
                alp.push_back(cur.substr(1));
            else
                bet.push_back(cur);

            cur = "";
        }
    }

    // Handle last production
    if (!cur.empty())
    {
        if (cur[0] == nt)
            alp.push_back(cur.substr(1));
        else
            bet.push_back(cur);
    }

    // Construct transformed grammar
    res += nt;
    res += " -> ";

    for (int i = 0; i < bet.size(); i++)
    {
        res += bet[i] + string(1, nt) + "'";

        if (i != bet.size() - 1)
            res += " | ";
    }

    res += "\n";

    res += string(1, nt) + "' -> ";

    for (int i = 0; i < alp.size(); i++)
    {
        res += alp[i] + string(1, nt) + "'";

        if (i != alp.size() - 1)
            res += " | ";
    }

    res += " | epsilon";

    return res;
}

int main()
{
    char nt;
    string rhs;

    cout << "Enter the variable: ";
    cin >> nt;

    cout << "Enter the grammar RHS: ";
    cin >> rhs;

    cout << "\nGrammar after removing left recursion:\n";

    cout << rem(rhs, nt);

    return 0;
}

/*
------------------------------------------------------------
LEFT RECURSION REMOVAL IN COMPILER DESIGN
------------------------------------------------------------

WHAT IS LEFT RECURSION?

A grammar is called left recursive if a non-terminal
calls itself at the leftmost side of its production.

FORM:

    A -> Aα | β

where:
    A  = non-terminal
    α  = some grammar symbols
    β  = production not starting with A

EXAMPLE:

    E -> E+T | T

Here E appears again at the leftmost side,
so this is LEFT RECURSION.

------------------------------------------------------------
WHY REMOVE LEFT RECURSION?

Top-down parsers like:
    - Recursive Descent Parser
    - LL(1) Parser

cannot handle left recursive grammars because they
enter infinite recursion.

Example:
    E -> E+T

E calls E again immediately forever.

------------------------------------------------------------
LEFT RECURSION REMOVAL RULE

Original Grammar:

    A -> Aα | β

Converted Grammar:

    A  -> βA'
    A' -> αA' | ε

where:
    ε = epsilon (empty production)

------------------------------------------------------------
EXAMPLE

INPUT GRAMMAR:

    E -> E+T | T

AFTER REMOVAL:

    E  -> TE'
    E' -> +TE' | epsilon

------------------------------------------------------------
SAMPLE INPUT

Enter variable:
E

Enter grammar:
E+T|T

------------------------------------------------------------
SAMPLE OUTPUT

E -> TE'
E' -> +TE' | epsilon

------------------------------------------------------------
*/
