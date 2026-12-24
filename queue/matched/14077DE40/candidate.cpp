#include <new>

typedef unsigned long long size_t;

struct Entry_14077DE40
{
    void* aValues[3];               // 0x00
};

struct EntryArray_14077DE40
{
    Entry_14077DE40* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_000000014077ED80(unsigned int nCapacity);   // 0x000000014077ED80

    void Push(Entry_14077DE40 tEntry)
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
            if (!sub_000000014077ED80(nGrow))
                return;
        }
        Entry_14077DE40* pSlot = &pData[nIndex];
        nSize = nNewSize;
        if (pSlot)
            *pSlot = tEntry;
    }
};

struct Context_14077DE40
{
    char aUnknown00[0x10];
    EntryArray_14077DE40 tEntries;  // 0x10
};

struct Owner_14077DE40
{
    char aUnknown00[0x28];
    Context_14077DE40* pContext;    // 0x28
};

extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8

// Appends the three pointers as one entry to the current context's list, growing it by half again plus 8 when full.
// 0x000000014077DE40
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird)
{
    Entry_14077DE40 tEntry = { { pFirst, pSecond, pThird } };
    g_0000000141CFAEF8->pContext->tEntries.Push(tEntry);
}
