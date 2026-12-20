extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct __declspec(align(16)) Global_1407C14D0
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
Global_1407C14D0* sub_00000001407C14D0();   // 0x00000001407C14D0

struct ListHead_1407C1440;
bool sub_00000001407C1620(ListHead_1407C1440* pList, void* pQueue, void* pArg3, char nArg4);   // 0x00000001407C1620

struct Entry_14094F5B0
{
    unsigned int nKey;                  // 0x00
    char aPad04[0x0C];
    char aValue[0x30];                  // 0x10
};

struct Owner_14094F5B0
{
    char aPad[0xC8];
    volatile unsigned char nState;      // 0xC8
    char aPadC9[0xE0 - 0xC9];
    Entry_14094F5B0* pEntries;          // 0xE0
    unsigned long long nEntries;        // 0xE8
};

inline Entry_14094F5B0* End_14094F5B0(Owner_14094F5B0* pThis)
{
    return pThis->pEntries + pThis->nEntries;
}

inline Entry_14094F5B0* LowerBound_14094F5B0(Entry_14094F5B0* pFirst, Entry_14094F5B0* pLast, const unsigned int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_14094F5B0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

inline Entry_14094F5B0* Find_14094F5B0(Owner_14094F5B0* pThis, const unsigned int& nKey)
{
    Entry_14094F5B0* pEnd = End_14094F5B0(pThis);
    Entry_14094F5B0* pIt = LowerBound_14094F5B0(pThis->pEntries, pEnd, nKey);
    return (pIt != pEnd && !(nKey < pIt->nKey)) ? pIt : pEnd;
}

// Waits until the owner is ready (pumping the shared queue), then finds the entry for the key in the sorted table.
// 0x000000014094F5B0
void* sub_000000014094F5B0(Owner_14094F5B0* pThis, const unsigned int* pKey)
{
    while (pThis->nState != 4)
    {
        if (!sub_00000001407C1620(nullptr, sub_00000001407C14D0()->pUnknown1A0, nullptr, (char)0xFF))
            Sleep(0);
    }
    Entry_14094F5B0* pFound = Find_14094F5B0(pThis, *pKey);
    return pFound == End_14094F5B0(pThis) ? nullptr : pFound->aValue;
}
