struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(Payload_1402A5F60&& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct IAllocator_140BB4BD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759740[];   // 0x0000000141759740

// Array whose capacity's top bit marks storage it does not own (it then has to be copied, not taken over).
struct Array_140854370
{
    int* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

__forceinline void MoveArray_140854370(Array_140854370* pTo, Array_140854370* pFrom)
{
    pTo->pData = nullptr;
    pTo->nSize = 0;
    pTo->nCapacity = 0;
    int* pBegin = pFrom->pData;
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
    int* pEnd = (int*)((char*)pBegin + pFrom->nSize * sizeof(int));
    const long long nCount = pEnd - pBegin;
    pTo->pData = (int*)sub_0000000140BB4BD0()->Alloc(nCount * sizeof(int), 0x10);
    pTo->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFLL;
    const long long nDelta = (char*)pTo->pData - (char*)pBegin;
    for (; pBegin != pEnd; ++pBegin)
        *(int*)((char*)pBegin + nDelta) = *pBegin;
    pTo->nSize = nCount;
}

struct Bound_140854370
{
    Payload_1402A5F60 tPayload;             // 0x00
    Array_140854370 tArray;                 // 0xB8
    int nValue;                             // 0xD0
};
struct Event140854370
{
    void** pVTable;                         // 0x00
    Bound_140854370 tBound;                 // 0x08
};

__forceinline void MoveBound_140854370(Bound_140854370* pTo, Bound_140854370* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5F60(static_cast<Payload_1402A5F60&&>(pFrom->tPayload));
    MoveArray_140854370(&pTo->tArray, &pFrom->tArray);
    pTo->nValue = pFrom->nValue;
}

// Moves the callable into pWhere: the payload, the array (taken over, or copied when the source does not own its storage) and an int, then sets the final vtable.
// 0x0000000140854370
Event140854370* sub_0000000140854370(Event140854370* pThis, Event140854370* pWhere)
{
    Bound_140854370* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    MoveBound_140854370(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141759740;
    return pWhere;
}
