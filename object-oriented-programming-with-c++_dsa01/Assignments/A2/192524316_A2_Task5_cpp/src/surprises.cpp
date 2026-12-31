#include <iostream>

int standardGst{5};

void show(int gst = standardGst) { std::cout << "gst " << gst << '\n'; }

struct Counter {
    virtual void charge(int gst = 5) const { std::cout << "Counter " << gst << '\n'; }
    virtual ~Counter() = default;
};

struct FestivalCounter : Counter {
    void charge(int gst = 12) const override { std::cout << "Festival " << gst << '\n'; }
};

void tax(int base, int gst = 5) { std::cout << base << " at " << gst << '\n'; }

int main()
{
    show();                  // default is read at each call
    standardGst = 18;
    show();

    FestivalCounter festival;
    const Counter& c{festival};
    festival.charge();       // object's static type picks the default
    c.charge();              // derived body, BASE default

    tax(100);
    {
        void tax(int base, int gst = 18);   // legal local redeclaration
        tax(100);
    }

    void (*f)(int, int) = tax;   // a pointer carries no defaults
    f(100, 5);
}
