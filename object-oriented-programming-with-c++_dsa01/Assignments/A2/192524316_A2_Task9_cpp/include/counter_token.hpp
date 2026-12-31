#ifndef COUNTER_TOKEN_HPP
#define COUNTER_TOKEN_HPP

namespace cafe {

// Static design for ONE counter: the counts exist once, not once per order.
class CounterToken {
public:
    CounterToken();
    CounterToken(const CounterToken&) = delete;              // no uncounted copies
    CounterToken& operator=(const CounterToken&) = delete;

    bool serve();                  // explicit: destruction is not service
    int number() const { return number_; }
    static int issued() { return next_; }
    static int waiting() { return waiting_; }

private:
    static int next_;              // declared here, defined once in the .cpp
    static int waiting_;
    int number_;
    bool served_{false};
};

}  // namespace cafe
#endif
