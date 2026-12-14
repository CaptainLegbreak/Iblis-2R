void sub_000000014091C340(void* pItem);   // 0x000000014091C340

struct OwnedPtr_140576210
{
    void* pItem;

    OwnedPtr_140576210(OwnedPtr_140576210&& other) : pItem(other.pItem) { other.pItem = nullptr; }
    ~OwnedPtr_140576210() { if (pItem) sub_000000014091C340(pItem); }
    OwnedPtr_140576210& operator=(OwnedPtr_140576210&& other)
    {
        if (pItem)
            sub_000000014091C340(pItem);
        pItem = other.pItem;
        other.pItem = nullptr;
        return *this;
    }
};

struct Entry_140576210
{
    OwnedPtr_140576210 tItem;               // 0x00
    double dValue;                          // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
};

struct Owner_140576210
{
    char unk0x00[0x38];
    Entry_140576210* pEntries;              // 0x38
};

// 0x0000000140576210
void sub_0000000140576210(Owner_140576210* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140576210& a = pThis->pEntries[nFirst];
    Entry_140576210& b = pThis->pEntries[nSecond];
    Entry_140576210 tTemp((Entry_140576210&&)a);
    a = (Entry_140576210&&)b;
    b = (Entry_140576210&&)tTemp;
}
