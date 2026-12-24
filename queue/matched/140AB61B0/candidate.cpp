// Calls the stored callback with its context, two zero arguments around the two caller values, and a true flag.
typedef void (*Fn140AB61B0)(void* pContext, void* pZero, void* pArg1, void* pArg2, bool bOn, void* pNull, int nZero);

struct Obj140AB61B0
{
    void* pUnk0;            // +0x00
    Fn140AB61B0 pfnCall;    // +0x08
    void* pContext;         // +0x10
};

// 0x0000000140AB61B0
void sub_0000000140AB61B0(Obj140AB61B0* pThis, void* pArg1, void* pArg2)
{
    pThis->pfnCall(pThis->pContext, nullptr, pArg1, pArg2, true, nullptr, 0);
}
