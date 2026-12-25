extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0F08[];   // 0x00000001416D0F08
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Captures_14107DDD0
{
    alignas(8) char tObject[0x38];    // 0x00
    void* pTail;                       // 0x38
    void CopyFrom(const Captures_14107DDD0& tOther)
    {
        ((void*)sub_00000001400660D0((unsigned long long*)tObject, (const unsigned long long*)tOther.tObject));
        pTail = tOther.pTail;
    }
};

struct Callable_14107DDD0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_14107DDD0 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x000000014107DDD0
Callable_14107DDD0* sub_000000014107DDD0(const Callable_14107DDD0* pThis, Callable_14107DDD0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D0F08;
    return pWhere;
}
