extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE578[];   // 0x00000001417BE578
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Captures_141102190
{
    alignas(8) char tObject[0x38];    // 0x00
    void* pTail;                       // 0x38
    void CopyFrom(const Captures_141102190& tOther)
    {
        ((void*)sub_000000014006B8F0((unsigned long long*)tObject, (const unsigned long long*)tOther.tObject));
        pTail = tOther.pTail;
    }
};

struct Callable_141102190
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_141102190 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x0000000141102190
Callable_141102190* sub_0000000141102190(const Callable_141102190* pThis, Callable_141102190* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BE578;
    return pWhere;
}
