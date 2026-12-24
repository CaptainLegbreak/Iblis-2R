extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct __declspec(align(16)) Global_140750C80
{
    bool bEnabled;                  // 0x000
    void* pData;                    // 0x008
    unsigned long long nCount;      // 0x010
    unsigned long long nCapacity;   // 0x018, top bit set while pData is the inline storage
    char aStorage[0x180];           // 0x020
    void* pUnknown1A0;              // 0x1A0
    const void* pTable;             // 0x1A8
    void* pUnknown1B0;              // 0x1B0
    void* pUnknown1B8;              // 0x1B8
    void* pUnknown1C0;              // 0x1C0
    void* pUnknown1C8;              // 0x1C8
    void* pUnknown1D0;              // 0x1D0
};
Global_140750C80* sub_0000000140750C80();   // 0x0000000140750C80

struct ListHead_140750BF0;
bool sub_0000000140750DD0(ListHead_140750BF0* pList, void* pQueue, void* pArg3, char nArg4);   // 0x0000000140750DD0

struct Entry_1408DDC80
{
    unsigned int nKey;                  // 0x00
    char aPad04[0x0C];
    char aValue[0x30];                  // 0x10
};

struct Owner_1408DDC80
{
    char aPad[0xC8];
    volatile unsigned char nState;      // 0xC8
    char aPadC9[0xE0 - 0xC9];
    Entry_1408DDC80* pEntries;          // 0xE0
    unsigned long long nEntries;        // 0xE8
};

struct Iter_1408DDC80
{
    Entry_1408DDC80* p;
    Iter_1408DDC80(Entry_1408DDC80* q) : p(q) {}
    bool operator==(const Iter_1408DDC80& o) const { return p == o.p; }
    bool operator!=(const Iter_1408DDC80& o) const { return p != o.p; }
};

inline Iter_1408DDC80 Begin_1408DDC80(Owner_1408DDC80* pThis)
{
    return Iter_1408DDC80(pThis->pEntries);
}

inline Iter_1408DDC80 End_1408DDC80(Owner_1408DDC80* pThis)
{
    return Iter_1408DDC80(pThis->pEntries + pThis->nEntries);
}

inline Iter_1408DDC80 LowerBound_1408DDC80(Iter_1408DDC80 tFirst, Iter_1408DDC80 tLast, const unsigned int& nKey)
{
    Entry_1408DDC80* pFirst = tFirst.p;
    Entry_1408DDC80* pLast = tLast.p;
    while (pFirst != pLast)
    {
        Entry_1408DDC80* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return Iter_1408DDC80(pFirst);
}

inline Iter_1408DDC80 Find_1408DDC80(Owner_1408DDC80* pThis, const unsigned int& nKey)
{
    Iter_1408DDC80 tEnd = End_1408DDC80(pThis);
    Iter_1408DDC80 tIt = LowerBound_1408DDC80(Begin_1408DDC80(pThis), tEnd, nKey);
    return (tIt != tEnd && !(nKey < tIt.p->nKey)) ? tIt : tEnd;
}

// Waits until the owner is ready (pumping the shared queue), then finds the entry for the key in the sorted table.
// 0x00000001408DDC80
void* sub_00000001408DDC80(Owner_1408DDC80* pThis, const unsigned int* pKey)
{
    while (pThis->nState != 4)
    {
        if (!sub_0000000140750DD0(nullptr, sub_0000000140750C80()->pUnknown1A0, nullptr, (char)0xFF))
            Sleep(0);
    }
    Iter_1408DDC80 tFound = Find_1408DDC80(pThis, *pKey);
    return tFound == End_1408DDC80(pThis) ? nullptr : tFound.p->aValue;
}
