int total(int paise, int gst = 5);
int total(int paise, int gst = 5) { return paise + paise * gst / 100; }
int main() { return total(100); }
