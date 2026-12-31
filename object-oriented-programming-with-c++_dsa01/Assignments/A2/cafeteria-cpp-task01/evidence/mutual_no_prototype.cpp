// Each function needs the other, so no definition order can work.
bool isEvenToken(int n) { return n == 0 ? true : isOddToken(n - 1); }
bool isOddToken(int n) { return n == 0 ? false : isEvenToken(n - 1); }
int main() { return isEvenToken(4) ? 0 : 1; }
