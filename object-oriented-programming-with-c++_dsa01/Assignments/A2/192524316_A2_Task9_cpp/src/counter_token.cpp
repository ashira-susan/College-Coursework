#include "counter_token.hpp"

namespace cafe {

int CounterToken::next_{0};        // the one definition of each static member
int CounterToken::waiting_{0};

CounterToken::CounterToken() : number_{++next_} { ++waiting_; }

bool CounterToken::serve()
{
    if (served_) return false;     // cannot be served twice
    served_ = true;
    --waiting_;
    return true;
}

}  // namespace cafe
