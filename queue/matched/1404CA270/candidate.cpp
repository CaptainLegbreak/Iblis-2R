struct Key_1404CA270
{
    float fTime;                        // 0x00
    unsigned long long n08;             // 0x08
    unsigned long long n10;             // 0x10

    Key_1404CA270(const Key_1404CA270& other) : fTime(other.fTime), n08(other.n08), n10(other.n10) {}
    Key_1404CA270& operator=(const Key_1404CA270&) = default;
};

struct Entry_1404CA270
{
    Key_1404CA270 key0;                 // 0x00
    Key_1404CA270 key1;                 // 0x18
    Key_1404CA270 key2;                 // 0x30
    Key_1404CA270 key3;                 // 0x48
};

struct Owner_1404CA270
{
    char pad0x00[0x38];
    Entry_1404CA270* pEntries;          // 0x38
};

static inline void Swap_1404CA270(Entry_1404CA270& a, Entry_1404CA270& b)
{
    Entry_1404CA270 tmp = a;
    a = b;
    b = tmp;
}

// Swaps two entries of the owner's array.
// 0x00000001404CA270
void sub_00000001404CA270(Owner_1404CA270* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_1404CA270(pThis->pEntries[nFirst], pThis->pEntries[nSecond]);
}
