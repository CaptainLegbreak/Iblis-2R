struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(Payload_14025E210&& other);   // 0x000000014025D300
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct IAllocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C5B8[];   // 0x000000014166C5B8

// Array whose capacity's top bit marks storage it does not own (it then has to be copied, not taken over).
struct Array_1407E31C0
{
    int* pData;                             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

__forceinline void MoveArray_1407E31C0(Array_1407E31C0* pTo, Array_1407E31C0* pFrom)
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
    pTo->pData = (int*)sub_0000000140B3AC60()->Alloc(nCount * sizeof(int), 0x10);
    pTo->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFLL;
    const long long nDelta = (char*)pTo->pData - (char*)pBegin;
    for (; pBegin != pEnd; ++pBegin)
        *(int*)((char*)pBegin + nDelta) = *pBegin;
    pTo->nSize = nCount;
}

struct Bound_1407E31C0
{
    Payload_14025E210 tPayload;             // 0x00
    Array_1407E31C0 tArray;                 // 0xB8
    int nValue;                             // 0xD0
};
struct Event1407E31C0
{
    void** pVTable;                         // 0x00
    Bound_1407E31C0 tBound;                 // 0x08
};

__forceinline void MoveBound_1407E31C0(Bound_1407E31C0* pTo, Bound_1407E31C0* pFrom)
{
    new (&pTo->tPayload) Payload_14025E210(static_cast<Payload_14025E210&&>(pFrom->tPayload));
    MoveArray_1407E31C0(&pTo->tArray, &pFrom->tArray);
    pTo->nValue = pFrom->nValue;
}

// Moves the callable into pWhere: the payload, the array (taken over, or copied when the source does not own its storage) and an int, then sets the final vtable.
// 0x00000001407E31C0
Event1407E31C0* sub_00000001407E31C0(Event1407E31C0* pThis, Event1407E31C0* pWhere)
{
    Bound_1407E31C0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    MoveBound_1407E31C0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014166C5B8;
    return pWhere;
}
