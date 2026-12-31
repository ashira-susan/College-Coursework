#include <iostream>

class Token {
    static int next;
    static int served;
    int no;
public:
    Token() : no(++next) {}
    ~Token() { ++served; }
    int number() const { return no; }
    static int issued() { return next; }
    static int pending() { return next - served; }
};
int Token::next = 0;
int Token::served = 0;

int main()
{
    Token a;
    {
        Token b, c;
        std::cout << b.number() << ' ' << c.number() << ' ' << Token::pending() << '\n';
    }
    Token d;
    std::cout << d.number() << ' ' << Token::issued() << ' ' << Token::pending() << '\n';
}
