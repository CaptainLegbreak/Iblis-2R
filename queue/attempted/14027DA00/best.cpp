// iblis: std:c++17
// Builds a keyed array from a key and a list: the entries go into its own 15-entry buffer, or into allocated storage when there are more.
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_14027DA00
{
    int a00[14];                            // 0x00
};
struct Source_14027DA00
{
    int nKey;                               // 0x00
    const Entry_14027DA00* pEntries;        // 0x08
    unsigned long long nEntries;            // 0x10
};
struct EntryArray_14027DA00
{
    Entry_14027DA00* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nWhole;              // 0x10, the top bit says the storage is the own buffer
    unsigned long long aBuffer[1];          // 0x18

    __forceinline EntryArray_14027DA00(const Source_14027DA00& tSource)
    {
        nSize = 0;
        nWhole = 0x800000000000000Full;
        pData = (Entry_14027DA00*)aBuffer;
        Assign(tSource.pEntries, tSource.pEntries + tSource.nEntries);
    }
    __forceinline void Assign(const Entry_14027DA00* pFirst, const Entry_14027DA00* pLast)
    {
        long long nCount = pLast - pFirst;
        if (nCount)
        {
            if ((unsigned long long)nCount > 15)
            {
                Entry_14027DA00* pNew = (Entry_14027DA00*)sub_0000000140B3AC60()->Allocate(nCount * sizeof(Entry_14027DA00), 0x10);
                pData = pNew;
                nWhole = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            Entry_14027DA00* pOut = pData;
            for (; pFirst != pLast; ++pFirst, ++pOut)
                new (pOut) Entry_14027DA00(*pFirst);
            nSize = nCount;
        }
    }
};
struct Keyed_14027DA00
{
    int nKey;                               // 0x00
    EntryArray_14027DA00 tEntries;          // 0x08

    __forceinline Keyed_14027DA00(const Source_14027DA00& tSource)
        : nKey(tSource.nKey), tEntries(tSource)
    {
    }
};

// 0x000000014027DA00
Keyed_14027DA00* sub_000000014027DA00(Keyed_14027DA00* pThis, const Source_14027DA00& tSource)
{
    return new (pThis) Keyed_14027DA00(tSource);
}
