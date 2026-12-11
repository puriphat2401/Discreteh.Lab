// Lab1-1.cpp — Fundamental propositional connectives
// Discrete Mathematics Lab 1, Activity 1
// Build: g++ -std=c++17 -Wall -Wextra Lab1-1.cpp -o Lab1-1

#include <iostream>
#include <initializer_list>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication: p -> q is equivalent to !p || q.
bool implies(bool p, bool q) { return !p || q; }

int main() {
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR",
                          "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    // T-first order: (T,T), (T,F), (F,T), (F,F)
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q,
                           p && q,          // conjunction
                           p || q,          // inclusive disjunction
                           p != q,          // exclusive disjunction (Boolean XOR)
                           implies(p, q),   // conditional
                           p == q,          // biconditional
                           !(p && q),       // NAND
                           !(p || q)})      // NOR
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
    return 0;
}
