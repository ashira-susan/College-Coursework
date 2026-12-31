long long bill(long long paise) { return paise; }
double bill(double amount) { return amount; }
float bill(float amount) { return amount; }

int main() { return static_cast<int>(bill(250)); }
