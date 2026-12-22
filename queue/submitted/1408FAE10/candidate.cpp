struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14088C930* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14088C930
{
    AllocatorFuncs_14088C930* pFuncs;
};
Allocator_14088C930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here

struct Array_14088C930
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014088B980(Array_14088C930* pArray, unsigned long long nCapacity);   // 0x000000014088B980

inline void Push_1408FAE10(Array_14088C930* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - (void* const*)pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014088B980(pArray, pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nCount;
}

struct Slot_1408FAE10
{
    char pad000[0x128];
    unsigned char nState;                   // 0x128
    char pad129[7];
    long long nKey;                         // 0x130
    char pad138[0x188 - 0x138];
};

struct List_1408FAE10
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Table_1408FAE10
{
    Slot_1408FAE10 aSlots[0x20];            // 0x0000
    unsigned long long nSlots;              // 0x3100
    char pad3108[0x3330 - 0x3108];
    Array_14088C930 tPending;               // 0x3330
    void sub_00000001408FAF30();            // 0x00000001408FAF30
    void Reset(const List_1408FAE10* pList);
};

// Clears every slot and the pending list, queues the given entries, then rebuilds.
// 0x00000001408FAE10
void Table_1408FAE10::Reset(const List_1408FAE10* pList)
{
    tPending.nCount = 0;
    for (Slot_1408FAE10* pSlot = aSlots, *pEnd = aSlots + nSlots; pSlot != pEnd; ++pSlot)
    {
        pSlot->nState = 0xFF;
        pSlot->nKey = -1;
    }
    for (void** p = pList->pData; p != pList->pData + pList->nCount; ++p)
    {
        void* pValue = *p;
        Push_1408FAE10(&tPending, pValue);
    }
    sub_00000001408FAF30();
}
