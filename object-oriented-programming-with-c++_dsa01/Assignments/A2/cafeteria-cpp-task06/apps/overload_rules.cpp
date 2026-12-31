// Task 6: const and reference overloads, and two surprising selections.
#include <iostream>
#include <string>

void take(int&)       { std::cout << "int&        "; }
void take(const int&) { std::cout << "const int&  "; }
void take(int&&)      { std::cout << "int&&       "; }

void label(bool)               { std::cout << "bool "; }
void label(const std::string&) { std::cout << "string "; }

struct Tray {
    void peek()       { std::cout << "non-const "; }
    void peek() const { std::cout << "const "; }
};

int main() {
    int a = 5;
    const int b = 6;
    take(a); take(b); take(7);
    std::cout << '\n';
    Tray t;
    const Tray& view = t;
    t.peek(); view.peek();
    std::cout << '\n';
    label("tea");               // pointer -> bool beats const char* -> string
    label(std::string("tea"));
    std::cout << '\n';
}
