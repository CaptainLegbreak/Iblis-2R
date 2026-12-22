struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDBB0[];   // 0x00000001417BDBB0
extern void* g_00000001417E1048[];   // 0x00000001417E1048

struct Value_141224CB0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30

    void MergeFrom(const Value_141224CB0* pFrom);   // 0x0000000141224CB0
};

struct Bound_1410F7920
{
    Payload_1413832F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    Value_141224CB0 tValue;                 // 0x28
    unsigned long long nTail;               // 0x60
};
struct Callable_1410F7920
{
    void** pVtbl;                           // 0x00
    Bound_1410F7920 tBound;                 // 0x08
};

__forceinline void CopyValue_1410F7920(Value_141224CB0* pTo, const Value_141224CB0* pFrom)
{
    pTo->pVtbl = g_00000001417E1048;
    pTo->p08 = nullptr;
    pTo->p18 = nullptr;
    pTo->p20 = nullptr;
    pTo->p10 = nullptr;
    pTo->n2C = 0;
    pTo->n30 = 0;
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_1410F7920(Bound_1410F7920* pTo, const Bound_1410F7920* pFrom)
{
    new (&pTo->tHead) Payload_1413832F0(pFrom->tHead);
    CopyValue_1410F7920(&pTo->tValue, &pFrom->tValue);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the bound head, value and tail.
// 0x00000001410F7920
Callable_1410F7920* sub_00000001410F7920(const Callable_1410F7920* pThis, Callable_1410F7920* pWhere)
{
    const Bound_1410F7920* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_1410F7920(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BDBB0;
    return pWhere;
}
