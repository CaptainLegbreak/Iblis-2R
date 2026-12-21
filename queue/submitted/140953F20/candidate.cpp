// 0x0000000140953F20
#include <intrin.h>

// The shared, reference-counted body of a string: count, length, capacity, then the characters.
struct StringRep_14057B2E0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
extern StringRep_14057B2E0 g_0000000141D2C200;   // 0x0000000141D2C200

struct Quad_140953F20
{
    int a[4];
};

struct Entry_140953F20
{
    StringRep_14057B2E0* pName;   // +0x00
    int nId;                      // +0x08
    Quad_140953F20 tData;         // +0x0C
};

struct Array_140953F20
{
    Entry_140953F20* pData;            // +0x00
    unsigned long long nSize;          // +0x08
    unsigned long long nCapacity;      // +0x10, top bit is a flag

    unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFull; }
};

bool sub_0000000140954040(Array_140953F20* pArray, unsigned long long nWanted, unsigned long long nExtra);   // 0x0000000140954040

// Appends an entry, moving its name out; returns the new entry, or the last one if the array could not grow.
// 0x0000000140953F20
Entry_140953F20* sub_0000000140953F20(Array_140953F20* pArray, Entry_140953F20* pEntry)
{
    Entry_140953F20* pLast = &pArray->pData[pArray->nSize - 1];
    if (pArray->nSize == pArray->Capacity()
        && !sub_0000000140954040(pArray, pArray->Capacity() + 1, 10)
        && !sub_0000000140954040(pArray, pArray->Capacity() + 1, 1))
    {
        return pLast;
    }

    Entry_140953F20* pSlot = pArray->pData + pArray->nSize;
    pSlot->pName = pEntry->pName;
    _InterlockedIncrement(&g_0000000141D2C200.nRefs);
    pEntry->pName = &g_0000000141D2C200;
    pSlot->nId = pEntry->nId;
    pSlot->tData = pEntry->tData;
    ++pArray->nSize;
    return pSlot;
}
