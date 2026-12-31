// Three ways to compare two orders.
class FriendOrder {
    long long paise;
public:
    explicit FriendOrder(long long p) : paise(p) {}
    friend bool costlier(const FriendOrder& a, const FriendOrder& b);
};
bool costlier(const FriendOrder& a, const FriendOrder& b) { return a.paise > b.paise; }

class MemberOrder {
    long long paise;
public:
    explicit MemberOrder(long long p) : paise(p) {}
    bool costlierThan(const MemberOrder& other) const { return paise > other.paise; }
};

class GetterOrder {
    long long paise;
public:
    explicit GetterOrder(long long p) : paise(p) {}
    long long total() const { return paise; }
};
bool costlier(const GetterOrder& a, const GetterOrder& b) { return a.total() > b.total(); }

// One caller per design, so that the generated code can be compared.
bool useFriend(const FriendOrder& a, const FriendOrder& b) { return costlier(a, b); }
bool useMember(const MemberOrder& a, const MemberOrder& b) { return a.costlierThan(b); }
bool useGetter(const GetterOrder& a, const GetterOrder& b) { return costlier(a, b); }
