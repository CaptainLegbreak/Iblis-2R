struct Key_140538B10
{
    float fTime;                        // 0x00
    unsigned long long n08;             // 0x08
    unsigned long long n10;             // 0x10

    Key_140538B10(const Key_140538B10& other) : fTime(other.fTime), n08(other.n08), n10(other.n10) {}
    Key_140538B10& operator=(const Key_140538B10&) = default;
};

struct Entry_140538B10
{
    Key_140538B10 key0;                 // 0x00
    Key_140538B10 key1;                 // 0x18
    Key_140538B10 key2;                 // 0x30
    Key_140538B10 key3;                 // 0x48
};

struct Owner_140538B10
{
    char pad0x00[0x38];
    Entry_140538B10* pEntries;          // 0x38
};

static inline void Swap_140538B10(Entry_140538B10& a, Entry_140538B10& b)
{
    Entry_140538B10 tmp = a;
    a = b;
    b = tmp;
}

// Swaps two entries of the owner's array.
// 0x0000000140538B10
void sub_0000000140538B10(Owner_140538B10* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_140538B10(pThis->pEntries[nFirst], pThis->pEntries[nSecond]);
}
