// 0x00000001408E1210
#include <intrin.h>

// The shared, reference-counted body of a string: count, length, capacity, then the characters.
struct StringRep_14050C8D0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
extern StringRep_14050C8D0 g_0000000141C3CFE0;   // 0x0000000141C3CFE0

struct Quad_1408E1210
{
    int a[4];
};

struct Entry_1408E1210
{
    StringRep_14050C8D0* pName;   // +0x00
    int nId;                      // +0x08
    Quad_1408E1210 tData;         // +0x0C
};

struct Array_1408E1210
{
    Entry_1408E1210* pData;            // +0x00
    unsigned long long nSize;          // +0x08
    unsigned long long nCapacity;      // +0x10, top bit is a flag

    unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFull; }
};

bool sub_00000001408E1330(Array_1408E1210* pArray, unsigned long long nWanted, unsigned long long nExtra);   // 0x00000001408E1330

// Appends an entry, moving its name out; returns the new entry, or the last one if the array could not grow.
// 0x00000001408E1210
Entry_1408E1210* sub_00000001408E1210(Array_1408E1210* pArray, Entry_1408E1210* pEntry)
{
    Entry_1408E1210* pLast = &pArray->pData[pArray->nSize - 1];
    if (pArray->nSize == pArray->Capacity()
        && !sub_00000001408E1330(pArray, pArray->Capacity() + 1, 10)
        && !sub_00000001408E1330(pArray, pArray->Capacity() + 1, 1))
    {
        return pLast;
    }

    Entry_1408E1210* pSlot = pArray->pData + pArray->nSize;
    pSlot->pName = pEntry->pName;
    _InterlockedIncrement(&g_0000000141C3CFE0.nRefs);
    pEntry->pName = &g_0000000141C3CFE0;
    pSlot->nId = pEntry->nId;
    pSlot->tData = pEntry->tData;
    ++pArray->nSize;
    return pSlot;
}
