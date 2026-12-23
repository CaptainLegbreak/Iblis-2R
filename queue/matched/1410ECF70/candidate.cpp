struct Message_1411B76C0;
Message_1411B76C0* sub_00000001411B76C0(Message_1411B76C0* pThis, void* pArena);   // 0x00000001411B76C0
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
extern void* g_00000001417BD610[];   // 0x00000001417BD610

struct Bound_1410ECF70
{
    Payload_1413832F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x60];                       // 0x28
    unsigned long long nTail;               // 0x88
};
struct Callable_1410ECF70
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410ECF70 tBound;                 // 0x10
};

__forceinline void CopyBound_1410ECF70(Bound_1410ECF70* pTo, const Bound_1410ECF70* pFrom)
{
    new (&pTo->tHead) Payload_1413832F0(pFrom->tHead);
    sub_00000001411B76C0((Message_1411B76C0*)pTo->tBody, (void*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, body and tail.
// 0x00000001410ECF70
Callable_1410ECF70* sub_00000001410ECF70(const Callable_1410ECF70* pThis, Callable_1410ECF70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410ECF70(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BD610;
    return pWhere;
}
