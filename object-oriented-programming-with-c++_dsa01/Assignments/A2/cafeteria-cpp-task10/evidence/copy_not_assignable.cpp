int priciestCopy(const int p[]) { return p[0]; }
const int& priciestView(const int p[]) { return p[0]; }
int main() {
    int a[] = {12000};
    priciestCopy(a) -= 1000;
    priciestView(a) -= 1000;
}
