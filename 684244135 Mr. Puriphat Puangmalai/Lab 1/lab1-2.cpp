// Lab1-2.cpp — Compound propositions with three variables
// Discrete Mathematics Lab 1, Activity 3
// Build: g++ -std=c++17 -Wall -Wextra Lab1-2.cpp -o Lab1-2

#include <iostream>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication: p -> q is equivalent to !p || q.
bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | "
            "NOT (p OR q) | (p AND q) -> r\n";

    bool sawTrue1 = false, sawFalse1 = false;
    bool sawTrue2 = false, sawFalse2 = false;
    bool sawTrue3 = false, sawFalse3 = false;

    // T-first order over all 2^3 = 8 assignments
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool e1 = (p && q) || !r;       // contingency
                bool e2 = !(p || q);            // contingency
                bool e3 = implies(p && q, r);   // contingency

                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << " | " << tf(!r) << " | "
                     << tf(e1) << " | " << tf(e2) << " | "
                     << tf(e3) << '\n';

                sawTrue1 = sawTrue1 || e1;
                sawFalse1 = sawFalse1 || !e1;
                sawTrue2 = sawTrue2 || e2;
                sawFalse2 = sawFalse2 || !e2;
                sawTrue3 = sawTrue3 || e3;
                sawFalse3 = sawFalse3 || !e3;
            }
        }
    }

    auto classify = [](bool sawTrue, bool sawFalse) -> const char* {
        if (sawTrue && !sawFalse) return "tautology";
        if (!sawTrue && sawFalse) return "contradiction";
        return "contingency";
    };

    cout << "\nClassification (based on all rows):\n";
    cout << "(p AND q) OR NOT r : " << classify(sawTrue1, sawFalse1) << '\n';
    cout << "NOT (p OR q)       : " << classify(sawTrue2, sawFalse2) << '\n';
    cout << "(p AND q) -> r     : " << classify(sawTrue3, sawFalse3) << '\n';

    return 0;
}
