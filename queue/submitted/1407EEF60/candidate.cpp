typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Entry_1407EEF60
{
    void* aValues[3];               // 0x00
};

struct EntryArray_1407EEF60
{
    Entry_1407EEF60* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0

    void Push(Entry_1407EEF60 tEntry)
    {
        unsigned int nIndex = nSize;
        unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return;
            }
            if (!sub_00000001407EFEA0(nGrow))
                return;
        }
        Entry_1407EEF60* pSlot = &pData[nIndex];
        nSize = nNewSize;
        if (pSlot)
            *pSlot = tEntry;
    }
};

struct Context_1407EEF60
{
    char aUnknown00[0x10];
    EntryArray_1407EEF60 tEntries;  // 0x10
};

struct Owner_1407EEF60
{
    char aUnknown00[0x28];
    Context_1407EEF60* pContext;    // 0x28
};

extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108

// Appends the three pointers as one entry to the current context's list, growing it by half again plus 8 when full.
// 0x00000001407EEF60
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird)
{
    Entry_1407EEF60 tEntry = { { pFirst, pSecond, pThird } };
    g_0000000141DEA108->pContext->tEntries.Push(tEntry);
}
