struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0570[];   // 0x00000001416D0570
extern void* g_00000001416F38D8[];   // 0x00000001416F38D8

struct Value_1411A0440
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30

    void MergeFrom(const Value_1411A0440* pFrom);   // 0x00000001411A0440
};

struct Bound_141073A30
{
    Payload_1410B91F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    Value_1411A0440 tValue;                 // 0x28
    unsigned long long nTail;               // 0x60
};
struct Callable_141073A30
{
    void** pVtbl;                           // 0x00
    Bound_141073A30 tBound;                 // 0x08
};

__forceinline void CopyValue_141073A30(Value_1411A0440* pTo, const Value_1411A0440* pFrom)
{
    pTo->pVtbl = g_00000001416F38D8;
    pTo->p08 = nullptr;
    pTo->p18 = nullptr;
    pTo->p20 = nullptr;
    pTo->p10 = nullptr;
    pTo->n2C = 0;
    pTo->n30 = 0;
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_141073A30(Bound_141073A30* pTo, const Bound_141073A30* pFrom)
{
    new (&pTo->tHead) Payload_1410B91F0(pFrom->tHead);
    CopyValue_141073A30(&pTo->tValue, &pFrom->tValue);
    pTo->nTail = pFrom->nTail;
}

// Builds the callable from its bound state: the head, the value and the tail.
// 0x0000000141073A30
Callable_141073A30* sub_0000000141073A30(Callable_141073A30* pThis, const Bound_141073A30* pFrom)
{
    pThis->pVtbl = g_000000014162B7F8;
    CopyBound_141073A30(&pThis->tBound, pFrom);
    pThis->pVtbl = g_00000001416D0570;
    return pThis;
}
