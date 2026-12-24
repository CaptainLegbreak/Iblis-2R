struct IAllocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AF560[];   // 0x00000001416AF560

// Array whose capacity's top bit marks storage it does not own (it then has to be copied, not taken over).
struct Array_140C92CC0
{
    unsigned long long* pData;              // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

struct Source_140C92CC0
{
    unsigned long long nId;                 // 0x00
    Array_140C92CC0 tArray;                 // 0x08
};

struct Event140C92CC0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Array_140C92CC0 tArray;                 // 0x10
};

__forceinline void MoveArray_140C92CC0(Array_140C92CC0* pTo, Array_140C92CC0* pFrom)
{
    pTo->pData = nullptr;
    pTo->nSize = 0;
    pTo->nCapacity = 0;
    unsigned long long* pBegin = pFrom->pData;
    if (pFrom->nCapacity >= 0)
    {
        pTo->pData = pBegin;
        pTo->nSize = pFrom->nSize;
        pTo->nCapacity = pFrom->nCapacity & 0x7FFFFFFFFFFFFFFFLL;
        pFrom->nCapacity &= (long long)0x8000000000000000ULL;
        pFrom->pData = nullptr;
        pFrom->nSize = 0;
        return;
    }
    unsigned long long* pEnd = (unsigned long long*)((char*)pBegin + pFrom->nSize * sizeof(unsigned long long));
    const long long nCount = pEnd - pBegin;
    pTo->pData = (unsigned long long*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(unsigned long long), 0x10);
    pTo->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFLL;
    unsigned long long* pOut = pTo->pData;
    for (; pBegin != pEnd; ++pBegin, ++pOut)
        *pOut = *pBegin;
    pTo->nSize = nCount;
}

// Constructor from the source: copies the id and takes over the array, copying it when the source does not own its storage, then sets the final vtable.
// 0x0000000140C92CC0
Event140C92CC0* sub_0000000140C92CC0(Event140C92CC0* pEvent, Source_140C92CC0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    MoveArray_140C92CC0(&pEvent->tArray, &pSource->tArray);
    pEvent->pVTable = g_00000001416AF560;
    return pEvent;
}
