extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD680[];   // 0x00000001417BD680
void* TupleMessage_1410ED460(void* pDest, const void* pSource);   // 0x00000001410EE890

struct Captures_1410EE4D0
{
    alignas(8) char tObject[0x68];    // 0x00
    void* pTail;                       // 0x68
    void CopyFrom(const Captures_1410EE4D0& tOther)
    {
        TupleMessage_1410ED460(tObject, tOther.tObject);
        pTail = tOther.pTail;
    }
};

struct Callable_1410EE4D0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;              // 0x08
    Captures_1410EE4D0 tCaptures;       // 0x10
};

// Copies the callable into pWhere: base vtable, captured state, derived vtable.
// 0x00000001410EE4D0
Callable_1410EE4D0* sub_00000001410EE4D0(const Callable_1410EE4D0* pThis, Callable_1410EE4D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->tCaptures.CopyFrom(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BD680;
    return pWhere;
}
