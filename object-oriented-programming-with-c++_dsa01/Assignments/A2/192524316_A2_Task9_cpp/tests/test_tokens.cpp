#include "counter_token.hpp"
#include "token_office.hpp"

#include <iostream>
#include <type_traits>

namespace {
int total{0}, failures{0};
void check(bool ok, const char* name)
{
    ++total;
    std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
    if (!ok) ++failures;
}
}  // namespace

int main()
{
    using namespace cafe;
    static_assert(!std::is_copy_constructible_v<CounterToken>);

    CounterToken a;
    check(a.number() == 1 && CounterToken::waiting() == 1, "first token is 1");
    {
        CounterToken b;
        check(b.number() == 2 && CounterToken::waiting() == 2, "second token is 2");
    }
    check(CounterToken::waiting() == 2, "destruction does not mean served");
    check(a.serve() && CounterToken::waiting() == 1, "serve reduces waiting");
    check(!a.serve() && CounterToken::waiting() == 1, "cannot serve twice");
    check(CounterToken::issued() == 2, "issued is unchanged by serving");

    TokenOffice x, y;
    check(x.issue(20261230) == 1 && x.issue(20261230) == 2, "office counts up");
    check(y.issue(20261230) == 1, "offices are independent");
    check(x.issue(20261231) == 1 && x.waiting() == 1, "restarts next day");
    check(x.serve() && !x.serve() && x.waiting() == 0, "waiting never negative");

    std::cout << total - failures << '/' << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
