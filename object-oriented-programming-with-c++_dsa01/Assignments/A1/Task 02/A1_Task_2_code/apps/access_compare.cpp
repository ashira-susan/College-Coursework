// Public member versus private member with an inline getter.
#include <type_traits>

struct OpenWallet {
    long long balance;
};

class ClosedWallet {
public:
    long long balance() const { return balance_; }

private:
    long long balance_ = 0;
};

static_assert(sizeof(OpenWallet) == sizeof(long long));
static_assert(sizeof(ClosedWallet) == sizeof(long long));

long long readOpen(const OpenWallet& w) { return w.balance; }
long long readClosed(const ClosedWallet& w) { return w.balance(); }
