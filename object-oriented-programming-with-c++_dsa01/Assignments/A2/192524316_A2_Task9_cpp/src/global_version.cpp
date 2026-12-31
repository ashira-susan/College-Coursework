// The weaker choice: a global that any code can change.
#include <iostream>

int g_nextToken{0};

int issueToken() { return ++g_nextToken; }
void unrelatedModule() { g_nextToken = 0; }

int main()
{
    std::cout << issueToken() << ' ';
    std::cout << issueToken() << ' ';
    unrelatedModule();
    std::cout << issueToken() << '\n';
}
