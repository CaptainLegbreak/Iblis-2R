extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D00D0[];   // 0x00000001416D00D0
void* TupleMessage_141069180(void* pDest, const void* pSource);   // 0x000000014106A5B0

struct Captures_14106A1F0
{
    alignas(8) char tObject[0x68];    // 0x00
    void* pTail;                       // 0x68
    void CopyFrom(const Captures_14106A1F0& tOther)
    {
        TupleMessage_141069180(tObject, tOther.tObject);
        pTail = tOther.pTail;
    }
};

struct Callable_14106A1F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_14106A1F0 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x000000014106A1F0
Callable_14106A1F0* sub_000000014106A1F0(const Callable_14106A1F0* pThis, Callable_14106A1F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D00D0;
    return pWhere;
}
