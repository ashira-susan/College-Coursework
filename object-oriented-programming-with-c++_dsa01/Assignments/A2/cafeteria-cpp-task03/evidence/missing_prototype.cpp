int main() {
    long long total = bill(25000);
    return total > 0 ? 0 : 1;
}

long long bill(long long paise) { return paise + paise * 5 / 100; }
