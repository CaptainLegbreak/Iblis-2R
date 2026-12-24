// 0x000000014052D3E0: swaps two 32-byte entries of the array at 0x38 by moving them; the owned pointer at 0x18
// moves with its entry.

struct Pair_14052D3E0
{
    float fFirst;
    float fSecond;
};

struct Owned_14052D3E0
{
    void* pObject;

    Owned_14052D3E0(Owned_14052D3E0&& tOther) : pObject(tOther.pObject) { tOther.pObject = 0; }
    Owned_14052D3E0& operator=(Owned_14052D3E0&& tOther)
    {
        void* pTemp = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTemp;
        return *this;
    }
};

struct Entry_14052D3E0
{
    int nId;                                // 0x00
    Pair_14052D3E0 tPair;                   // 0x04
    int nValue;                             // 0x0C
    int nExtra;                             // 0x10
    Owned_14052D3E0 tOwned;                 // 0x18
};

struct Array_14052D3E0
{
    char aUnk00[0x38];
    Entry_14052D3E0* pEntries;              // 0x38
};

// 0x000000014052D3E0
void sub_000000014052D3E0(Array_14052D3E0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14052D3E0& tA = pThis->pEntries[nFirst];
    Entry_14052D3E0& tB = pThis->pEntries[nSecond];
    Entry_14052D3E0 tTemp(static_cast<Entry_14052D3E0&&>(tA));
    tA = static_cast<Entry_14052D3E0&&>(tB);
    tB = static_cast<Entry_14052D3E0&&>(tTemp);
}
