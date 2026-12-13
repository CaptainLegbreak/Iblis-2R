// The virtual move of a callable: base vtable, two copied values and two moved pairs (the source's pairs are cleared), derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141802118[];   // 0x0000000141802118

struct Pair14138C0F0
{
    void* pFirst;
    void* pSecond;

    Pair14138C0F0(Pair14138C0F0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = 0;
        tOther.pSecond = 0;
    }

    Pair14138C0F0& operator=(Pair14138C0F0&& tOther)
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
    Pair14138C0F0 tFirst;
    Pair14138C0F0 tSecond;
};

struct Callable14138C0F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14138C0F0 tCapture;
};

// 0x000000014138C0F0
Callable14138C0F0* sub_000000014138C0F0(Callable14138C0F0* pThis, Callable14138C0F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = (Capture14138C0F0&&)pThis->tCapture;
    pWhere->pVtbl = g_0000000141802118;
    return pWhere;
}
