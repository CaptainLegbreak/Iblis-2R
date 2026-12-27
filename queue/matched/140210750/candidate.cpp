// Removes one unique modifier from a monster (D2Common MonsterUnique.cpp): the others keep their order and the freed
// entries at the end are zeroed.
#include "D2Assert.h"
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memcpy, memset)

struct D2MonsterDataStrc
{
    char p00[0x20];
    unsigned char nUMods[9];                // 0x20
};
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char p04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void* p00;
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long nSize, unsigned long long nAlignment);
    void* p10[2];
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UModBuffer { unsigned char a[9]; };

inline void* AllocMemory(unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfAlloc = pAllocator->pVtbl->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlignment);
}

inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->pfFree(pAllocator, pMemory);
}

inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->nUMods;
}

// Moves the entries equal to nValue behind the others through a temporary buffer; returns the first moved one.
inline unsigned char* Partition(unsigned char* pFirst, unsigned char* pLast, unsigned char nValue)
{
    UModBuffer* pBuffer = static_cast<UModBuffer*>(AllocMemory(sizeof(UModBuffer), 16));
    memset(pBuffer, 0, sizeof(*pBuffer));
    unsigned char* pOut = pFirst;
    unsigned char* pMoved = pBuffer->a;
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst != nValue)
        {
            if (pOut != pFirst)
                *pOut = *pFirst;
            ++pOut;
        }
        else
        {
            *pMoved = *pFirst;
            ++pMoved;
        }
    }
    memcpy(pOut, pBuffer->a, pMoved - pBuffer->a);
    FreeMemory(pBuffer);
    return pOut;
}

inline void Fill(unsigned char* pFirst, unsigned char* pLast, unsigned char nValue)
{
    const long long nCount = pLast - pFirst;
    if (nCount > 0)
        memset(pFirst, nValue, nCount);
}

// 0x0000000140210750
void sub_0000000140210750(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    unsigned char* const pUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pUMods)
        return;
    unsigned char* const pLast = pUMods + 9;
    Fill(Partition(pUMods, pLast, 22), pLast, 0);
}
