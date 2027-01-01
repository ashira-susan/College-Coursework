struct Item { int paise = 0; };
int total(const Item items[]) {
    int sum = 0;
    for (const Item& i : items) sum += i.paise;   // items is only a pointer
    return sum;
}
