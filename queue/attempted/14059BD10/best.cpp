// 0x000000014059BD10: swaps two 32-byte entries of the array at 0x38 by moving them; the owned pointer at 0x18
// moves with its entry.

struct Pair_14059BD10
{
    float fFirst;
    float fSecond;
};

struct Owned_14059BD10
{
    void* pObject;

    Owned_14059BD10(Owned_14059BD10&& tOther) : pObject(tOther.pObject) { tOther.pObject = 0; }
    Owned_14059BD10& operator=(Owned_14059BD10&& tOther)
    {
        void* pTemp = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTemp;
        return *this;
    }
};

struct Entry_14059BD10
{
    int nId;                                // 0x00
    Pair_14059BD10 tPair;                   // 0x04
    int nValue;                             // 0x0C
    int nExtra;                             // 0x10
    Owned_14059BD10 tOwned;                 // 0x18
};

struct Array_14059BD10
{
    char aUnk00[0x38];
    Entry_14059BD10* pEntries;              // 0x38
};

// 0x000000014059BD10
void sub_000000014059BD10(Array_14059BD10* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14059BD10& tA = pThis->pEntries[nFirst];
    Entry_14059BD10& tB = pThis->pEntries[nSecond];
    Entry_14059BD10 tTemp(static_cast<Entry_14059BD10&&>(tA));
    tA = static_cast<Entry_14059BD10&&>(tB);
    tB = static_cast<Entry_14059BD10&&>(tTemp);
}
