void sub_00000001408AAD30(void* pItem);   // 0x00000001408AAD30

struct OwnedPtr_140507800
{
    void* pItem;

    OwnedPtr_140507800(OwnedPtr_140507800&& other) : pItem(other.pItem) { other.pItem = nullptr; }
    ~OwnedPtr_140507800() { if (pItem) sub_00000001408AAD30(pItem); }
    OwnedPtr_140507800& operator=(OwnedPtr_140507800&& other)
    {
        if (pItem)
            sub_00000001408AAD30(pItem);
        pItem = other.pItem;
        other.pItem = nullptr;
        return *this;
    }
};

struct Entry_140507800
{
    OwnedPtr_140507800 tItem;               // 0x00
    double dValue;                          // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
};

struct Owner_140507800
{
    char unk0x00[0x38];
    Entry_140507800* pEntries;              // 0x38
};

// 0x0000000140507800
void sub_0000000140507800(Owner_140507800* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140507800& a = pThis->pEntries[nFirst];
    Entry_140507800& b = pThis->pEntries[nSecond];
    Entry_140507800 tTemp((Entry_140507800&&)a);
    a = (Entry_140507800&&)b;
    b = (Entry_140507800&&)tTemp;
}
