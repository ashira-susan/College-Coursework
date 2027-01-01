// Reconstruction of the original design, kept to evaluate it against the change.
#include <iostream>

constexpr int kMaxItems = 5;

class Order {
    static int lastToken_;              // one counter for the whole campus
    long long items_[kMaxItems]{};      // fixed array
    int count_ = 0;
public:
    static int nextToken() { return ++lastToken_; }
    bool add(long long paise) {
        if (paise <= 0 || count_ == kMaxItems) return false;
        items_[count_++] = paise;
        return true;
    }
    long long subtotal() const {
        long long s = 0;
        for (int i = 0; i < count_; ++i) s += items_[i];
        return s;
    }
    int size() const { return count_; }
    friend bool costlier(const Order& a, const Order& b);
};
int Order::lastToken_ = 0;

bool costlier(const Order& a, const Order& b) { return a.subtotal() > b.subtotal(); }

long long bill(long long paise, bool student = false, int gst = 5) {
    const long long net = paise - (student ? (paise * 10 + 50) / 100 : 0);
    return net + (net * gst + 50) / 100;
}
long long bill(const Order& o, bool student = false, int gst = 5) {
    return bill(o.subtotal(), student, gst);
}

int main() {
    for (int i = 1; i <= 3; ++i)
        std::cout << "block A order " << i << ": token " << Order::nextToken() << '\n';
    std::cout << "block B first order: token " << Order::nextToken() << '\n';
    std::cout << "next morning, block A: token " << Order::nextToken() << '\n';

    Order pre;
    int accepted = 0;
    for (int i = 0; i < 20; ++i) accepted += pre.add(1000) ? 1 : 0;
    std::cout << "pre-order of 20: accepted " << accepted
              << ", subtotal " << pre.subtotal() << '\n';

    std::cout << "student bill on 11500: " << bill(11500LL, true) << '\n';
    std::cout << "sizeof(Order) " << sizeof(Order) << '\n';
}
