// The virtual move of a callable: base vtable, two copied values and two moved pairs (the source's pairs are cleared), derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141714F78[];   // 0x0000000141714F78

struct Pair1412FD6C0
{
    void* pFirst;
    void* pSecond;

    Pair1412FD6C0(Pair1412FD6C0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = 0;
        tOther.pSecond = 0;
    }

    Pair1412FD6C0& operator=(Pair1412FD6C0&& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        tOther.pFirst = 0;
        tOther.pSecond = 0;
        return *this;
    }
};

struct Capture14138C0F0
{
    void* p00;
    void* p08;
    Pair1412FD6C0 tFirst;
    Pair1412FD6C0 tSecond;
};

struct Callable14138C0F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14138C0F0 tCapture;
};

// 0x00000001412FD6C0
Callable14138C0F0* sub_00000001412FD6C0(Callable14138C0F0* pThis, Callable14138C0F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = (Capture14138C0F0&&)pThis->tCapture;
    pWhere->pVtbl = g_0000000141714F78;
    return pWhere;
}
