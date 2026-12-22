struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFC48[];   // 0x00000001417BFC48
extern void* g_00000001417E7DE8[];   // 0x00000001417E7DE8

struct Value_141258FC0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    void MergeFrom(const Value_141258FC0* pFrom);   // 0x0000000141258FC0
};

struct Bound_141122AF0
{
    Payload_14113D830 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    Value_141258FC0 tValue;                 // 0x28
    char unk0x48[0x58 - 0x48];
    unsigned long long nTail;               // 0x58
};
struct Callable_141122AF0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141122AF0 tBound;                 // 0x10
};

__forceinline void CopyValue_141122AF0(Value_141258FC0* pTo, const Value_141258FC0* pFrom)
{
    pTo->pVtbl = g_00000001417E7DE8;
    pTo->p08 = nullptr;
    pTo->p10 = nullptr;
    pTo->p18 = nullptr;
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_141122AF0(Bound_141122AF0* pTo, const Bound_141122AF0* pFrom)
{
    new (&pTo->tHead) Payload_14113D830(pFrom->tHead);
    CopyValue_141122AF0(&pTo->tValue, &pFrom->tValue);
    pTo->nTail = pFrom->nTail;
}

struct Capture_141122AF0
{
    void* pContext;                         // 0x00
    Bound_141122AF0 tBound;                 // 0x08
};

// Builds the callable in pWhere from a capture: the context, then the bound head, value and tail.
// 0x0000000141122AF0
Callable_141122AF0* sub_0000000141122AF0(Callable_141122AF0* pWhere, const Capture_141122AF0* pCapture)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pCapture->pContext;
    CopyBound_141122AF0(&pWhere->tBound, &pCapture->tBound);
    pWhere->pVtbl = g_00000001417BFC48;
    return pWhere;
}
