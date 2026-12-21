// Resizes an array of 56-byte entries to nCount: destroys the entries past it, or grows the storage (to exactly
// nCount when there was none, else by half again plus 8) and default-constructs the new entries. False when the
// size overflows or the storage cannot grow.
#include <new>

struct Owner_140EF0120;
Owner_140EF0120* sub_0000000140EF0120(Owner_140EF0120* pThis);   // 0x0000000140EF0120

struct Pair_140EECCE0
{
    void* pFirst;
    void* pSecond;

    Pair_140EECCE0() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Entry_140EECCE0
{
    void* p00;                              // 0x00
    Pair_140EECCE0 tPair;                   // 0x08
    char unk0x18[0x10];
    void* p28;                              // 0x28
    unsigned int n30;                       // 0x30

    Entry_140EECCE0() : p00(nullptr), p28(nullptr), n30(0) {}
    ~Entry_140EECCE0()
    {
        sub_0000000140EF0120(reinterpret_cast<Owner_140EF0120*>(this));
    }
};

struct TripleArray_140EEEEC0;
bool sub_0000000140EEEEC0(TripleArray_140EEEEC0* pArray, unsigned int nCount);   // 0x0000000140EEEEC0

struct EntryArray_140EECCE0
{
    Entry_140EECCE0* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// 0x0000000140EECCE0
bool sub_0000000140EECCE0(EntryArray_140EECCE0* pArray, unsigned int nNewCount)
{
    unsigned int nCount = pArray->nCount;
    if (nNewCount < nCount)
    {
        Entry_140EECCE0* pEnd = pArray->pData + nCount;
        for (int i = (int)(nNewCount - nCount); i < 0; ++i)
            pEnd[i].~Entry_140EECCE0();
    }
    else if (nNewCount > nCount)
    {
        if (!pArray->nCapacity)
        {
            if (!sub_0000000140EEEEC0(reinterpret_cast<TripleArray_140EEEEC0*>(pArray), nNewCount))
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
            if (!sub_0000000140EEEEC0(reinterpret_cast<TripleArray_140EEEEC0*>(pArray), nGrow))
                return false;
        }
        Entry_140EECCE0* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nCount - nNewCount); i < 0; ++i)
        {
            Entry_140EECCE0* pEntry = &pEnd[i];
            if (pEntry)
                new (pEntry) Entry_140EECCE0();
        }
    }
    pArray->nCount = nNewCount;
    return true;
}
