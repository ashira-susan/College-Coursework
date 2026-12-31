// What loops, blocks, functions, copies and new do to the counts.
#include <iostream>

class Token {
    inline static int next{0};
    inline static int served{0};
    int no;
public:
    Token() : no(++next) {}
    ~Token() { ++served; }
    int number() const { return no; }
    static int issued() { return next; }
    static int pending() { return next - served; }
};

void show(const char* where)
{
    std::cout << where << ": issued " << Token::issued()
              << ", pending " << Token::pending() << '\n';
}

void oneOrder() { Token t; show("  inside function"); }
void printCopy(Token t) { std::cout << "  copy holds number " << t.number() << '\n'; }

int main()
{
    for (int i{0}; i < 3; ++i) { Token t; }
    show("after loop");
    { Token x, y; show("  inside block"); }
    show("after block");
    oneOrder();
    show("after function");
    Token* lost{new Token};          // never deleted
    show("after new without delete");
    {
        Token original;
        printCopy(original);         // copy constructor does not count
        printCopy(original);
        show("  after two copies");
    }
    show("after original destroyed");
    (void)lost;
}
