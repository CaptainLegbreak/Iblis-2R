struct Allocator_14081B530;
struct AllocatorFuncs_14081B530
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14081B530* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14081B530* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14081B530
{
    AllocatorFuncs_14081B530* pFuncs;
};
Allocator_14081B530* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is called through its function table here

struct Array_14081B530
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014081A580(Array_14081B530* pArray, unsigned long long nCapacity);   // 0x000000014081A580

inline void Push_140889A20(Array_14081B530* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - (void* const*)pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014081A580(pArray, pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nCount;
}

struct Slot_140889A20
{
    char pad000[0x128];
    unsigned char nState;                   // 0x128
    char pad129[7];
    long long nKey;                         // 0x130
    char pad138[0x188 - 0x138];
};

struct List_140889A20
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Table_140889A20
{
    Slot_140889A20 aSlots[0x20];            // 0x0000
    unsigned long long nSlots;              // 0x3100
    char pad3108[0x3330 - 0x3108];
    Array_14081B530 tPending;               // 0x3330
    void sub_0000000140889B40();            // 0x0000000140889B40
    void Reset(const List_140889A20* pList);
};

// Clears every slot and the pending list, queues the given entries, then rebuilds.
// 0x0000000140889A20
void Table_140889A20::Reset(const List_140889A20* pList)
{
    tPending.nCount = 0;
    for (Slot_140889A20* pSlot = aSlots, *pEnd = aSlots + nSlots; pSlot != pEnd; ++pSlot)
    {
        pSlot->nState = 0xFF;
        pSlot->nKey = -1;
    }
    for (void** p = pList->pData; p != pList->pData + pList->nCount; ++p)
    {
        void* pValue = *p;
        Push_140889A20(&tPending, pValue);
    }
    sub_0000000140889B40();
}
