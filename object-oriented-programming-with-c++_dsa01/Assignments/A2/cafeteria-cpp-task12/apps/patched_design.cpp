// The tempting patch: add a 'combo' default argument to bill().
#include <iostream>

long long bill(long long paise, bool student = false, bool combo = false, int gst = 5) {
    const int off = (student ? 10 : 0) + (combo ? 15 : 0);   // the two stack
    const long long net = paise - (paise * off + 50) / 100;
    return net + (net * gst + 50) / 100;
}

int main() {
    std::cout << "student + combo: " << bill(11500, true, true) << '\n';
    // An old call meaning "student, GST 12%". It still compiles.
    std::cout << "old call bill(11500, true, 12): " << bill(11500, true, 12) << '\n';
}
