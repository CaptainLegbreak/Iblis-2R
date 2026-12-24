// Resizes an array of 56-byte entries to nCount: destroys the entries past it, or grows the storage (to exactly
// nCount when there was none, else by half again plus 8) and default-constructs the new entries. False when the
// size overflows or the storage cannot grow.
#include <new>

struct Owner_140E6BDF0;
Owner_140E6BDF0* sub_0000000140E6BDF0(Owner_140E6BDF0* pThis);   // 0x0000000140E6BDF0

struct Pair_140E689B0
{
    void* pFirst;
    void* pSecond;

    Pair_140E689B0() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Entry_140E689B0
{
    void* p00;                              // 0x00
    Pair_140E689B0 tPair;                   // 0x08
    char unk0x18[0x10];
    void* p28;                              // 0x28
    unsigned int n30;                       // 0x30

    Entry_140E689B0() : p00(nullptr), p28(nullptr), n30(0) {}
    ~Entry_140E689B0()
    {
        sub_0000000140E6BDF0(reinterpret_cast<Owner_140E6BDF0*>(this));
    }
};

struct TripleArray_140E6AB90;
bool sub_0000000140E6AB90(TripleArray_140E6AB90* pArray, unsigned int nCount);   // 0x0000000140E6AB90

struct EntryArray_140E689B0
{
    Entry_140E689B0* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// 0x0000000140E689B0
bool sub_0000000140E689B0(EntryArray_140E689B0* pArray, unsigned int nNewCount)
{
    unsigned int nCount = pArray->nCount;
    if (nNewCount < nCount)
    {
        Entry_140E689B0* pEnd = pArray->pData + nCount;
        for (int i = (int)(nNewCount - nCount); i < 0; ++i)
            pEnd[i].~Entry_140E689B0();
    }
    else if (nNewCount > nCount)
    {
        if (!pArray->nCapacity)
        {
            if (!sub_0000000140E6AB90(reinterpret_cast<TripleArray_140E6AB90*>(pArray), nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nGrow;
            if (!nNewCount)
                nGrow = 8;
            else
            {
                nGrow = nNewCount + 8 + (nNewCount >> 1);
                if (nGrow < nNewCount)
                    return false;
            }
            if (!sub_0000000140E6AB90(reinterpret_cast<TripleArray_140E6AB90*>(pArray), nGrow))
                return false;
        }
        Entry_140E689B0* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nCount - nNewCount); i < 0; ++i)
        {
            Entry_140E689B0* pEntry = &pEnd[i];
            if (pEntry)
                new (pEntry) Entry_140E689B0();
        }
    }
    pArray->nCount = nNewCount;
    return true;
}
