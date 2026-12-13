struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179CB18[];   // 0x000000014179CB18

// Array whose capacity's top bit marks storage it does not own (it then has to be copied, not taken over).
struct Array_140D15720
{
    unsigned long long* pData;              // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

struct Source_140D15720
{
    unsigned long long nId;                 // 0x00
    Array_140D15720 tArray;                 // 0x08
};

struct Event140D15720
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Array_140D15720 tArray;                 // 0x10
};

__forceinline void MoveArray_140D15720(Array_140D15720* pTo, Array_140D15720* pFrom)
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
    pTo->pData = (unsigned long long*)sub_0000000140BB4BD0()->Alloc(nCount * sizeof(unsigned long long), 0x10);
    pTo->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFLL;
    unsigned long long* pOut = pTo->pData;
    for (; pBegin != pEnd; ++pBegin, ++pOut)
        *pOut = *pBegin;
    pTo->nSize = nCount;
}

// Constructor from the source: copies the id and takes over the array, copying it when the source does not own its storage, then sets the final vtable.
// 0x0000000140D15720
Event140D15720* sub_0000000140D15720(Event140D15720* pEvent, Source_140D15720* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    MoveArray_140D15720(&pEvent->tArray, &pSource->tArray);
    pEvent->pVTable = g_000000014179CB18;
    return pEvent;
}
