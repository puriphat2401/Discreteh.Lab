// Lab1-3.cpp — Verifying propositional equivalences exhaustively
// Discrete Mathematics Lab 1, Activity 4
// Build: g++ -std=c++17 -Wall -Wextra Lab1-3.cpp -o Lab1-3

#include <iostream>
#include <functional>
#include <string>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication: p -> q is equivalent to !p || q.
bool implies(bool p, bool q) { return !p || q; }

// Exhaustively compare two two-variable expressions over all 4 assignments.
bool check2(const string& law,
            function<bool(bool, bool)> lhs,
            function<bool(bool, bool)> rhs) {
    bool equivalent = true;
    for (bool p : {true, false})
        for (bool q : {true, false})
            equivalent = equivalent && (lhs(p, q) == rhs(p, q));
    cout << (equivalent ? "PASS" : "FAIL") << "  " << law << '\n';
    return equivalent;
}

// Exhaustively compare two three-variable expressions over all 8 assignments.
bool check3(const string& law,
            function<bool(bool, bool, bool)> lhs,
            function<bool(bool, bool, bool)> rhs) {
    bool equivalent = true;
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false})
                equivalent = equivalent && (lhs(p, q, r) == rhs(p, q, r));
    cout << (equivalent ? "PASS" : "FAIL") << "  " << law << '\n';
    return equivalent;
}

int main() {
    bool all = true;
    cout << "Verifying logical equivalences (exhaustive truth tables)\n\n";

    // Identity laws
    all &= check2("Identity:  p AND T = p",
                  [](bool p, bool) { return p && true; },
                  [](bool p, bool) { return p; });
    all &= check2("Identity:  p OR F  = p",
                  [](bool p, bool) { return p || false; },
                  [](bool p, bool) { return p; });

    // Domination laws
    all &= check2("Domination: p OR T  = T",
                  [](bool p, bool) { return p || true; },
                  [](bool, bool) { return true; });
    all &= check2("Domination: p AND F = F",
                  [](bool p, bool) { return p && false; },
                  [](bool, bool) { return false; });

    // Idempotent laws
    all &= check2("Idempotent: p AND p = p",
                  [](bool p, bool) { return p && p; },
                  [](bool p, bool) { return p; });
    all &= check2("Idempotent: p OR p  = p",
                  [](bool p, bool) { return p || p; },
                  [](bool p, bool) { return p; });

    // Double negation
    all &= check2("Double negation: NOT NOT p = p",
                  [](bool p, bool) { return !!p; },
                  [](bool p, bool) { return p; });

    // Commutative laws
    all &= check2("Commutative: p AND q = q AND p",
                  [](bool p, bool q) { return p && q; },
                  [](bool p, bool q) { return q && p; });
    all &= check2("Commutative: p OR q  = q OR p",
                  [](bool p, bool q) { return p || q; },
                  [](bool p, bool q) { return q || p; });

    // Associative laws
    all &= check3("Associative: (p AND q) AND r = p AND (q AND r)",
                  [](bool p, bool q, bool r) { return (p && q) && r; },
                  [](bool p, bool q, bool r) { return p && (q && r); });
    all &= check3("Associative: (p OR q) OR r = p OR (q OR r)",
                  [](bool p, bool q, bool r) { return (p || q) || r; },
                  [](bool p, bool q, bool r) { return p || (q || r); });

    // Distributive laws
    all &= check3("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
                  [](bool p, bool q, bool r) { return p && (q || r); },
                  [](bool p, bool q, bool r) { return (p && q) || (p && r); });
    all &= check3("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
                  [](bool p, bool q, bool r) { return p || (q && r); },
                  [](bool p, bool q, bool r) { return (p || q) && (p || r); });

    // De Morgan's laws
    all &= check2("De Morgan: NOT (p AND q) = (NOT p) OR (NOT q)",
                  [](bool p, bool q) { return !(p && q); },
                  [](bool p, bool q) { return !p || !q; });
    all &= check2("De Morgan: NOT (p OR q)  = (NOT p) AND (NOT q)",
                  [](bool p, bool q) { return !(p || q); },
                  [](bool p, bool q) { return !p && !q; });

    // Absorption laws
    all &= check2("Absorption: p OR (p AND q) = p",
                  [](bool p, bool q) { return p || (p && q); },
                  [](bool p, bool) { return p; });
    all &= check2("Absorption: p AND (p OR q) = p",
                  [](bool p, bool q) { return p && (p || q); },
                  [](bool p, bool) { return p; });

    // Negation laws
    all &= check2("Negation: p OR (NOT p)  = T",
                  [](bool p, bool) { return p || !p; },
                  [](bool, bool) { return true; });
    all &= check2("Negation: p AND (NOT p) = F",
                  [](bool p, bool) { return p && !p; },
                  [](bool, bool) { return false; });

    // Implication
    all &= check2("Implication: p -> q = (NOT p) OR q",
                  [](bool p, bool q) { return implies(p, q); },
                  [](bool p, bool q) { return !p || q; });
    all &= check2("Implication: NOT (p -> q) = p AND (NOT q)",
                  [](bool p, bool q) { return !implies(p, q); },
                  [](bool p, bool q) { return p && !q; });

    // Contraposition
    all &= check2("Contraposition: p -> q = (NOT q) -> (NOT p)",
                  [](bool p, bool q) { return implies(p, q); },
                  [](bool p, bool q) { return implies(!q, !p); });

    // Biconditional
    all &= check2("Biconditional: p <-> q = (p -> q) AND (q -> p)",
                  [](bool p, bool q) { return p == q; },
                  [](bool p, bool q) {
                      return implies(p, q) && implies(q, p);
                  });
    all &= check2("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
                  [](bool p, bool q) { return p == q; },
                  [](bool p, bool q) {
                      return (p && q) || (!p && !q);
                  });

    // XOR
    all &= check2("XOR: p XOR q = (p OR q) AND NOT (p AND q)",
                  [](bool p, bool q) { return p != q; },
                  [](bool p, bool q) {
                      return (p || q) && !(p && q);
                  });
    all &= check2("XOR: p XOR q = NOT (p <-> q)",
                  [](bool p, bool q) { return p != q; },
                  [](bool p, bool q) { return !(p == q); });

    cout << "\nAll equivalences hold: " << (all ? "YES" : "NO") << '\n';
    return all ? 0 : 1;
}
