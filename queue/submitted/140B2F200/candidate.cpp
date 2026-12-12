// Calls the stored callback with its context, two zero arguments around the two caller values, and a true flag.
typedef void (*Fn140B2F200)(void* pContext, void* pZero, void* pArg1, void* pArg2, bool bOn, void* pNull, int nZero);

struct Obj140B2F200
{
    void* pUnk0;            // +0x00
    Fn140B2F200 pfnCall;    // +0x08
    void* pContext;         // +0x10
};

// 0x0000000140B2F200
void sub_0000000140B2F200(Obj140B2F200* pThis, void* pArg1, void* pArg2)
{
    pThis->pfnCall(pThis->pContext, nullptr, pArg1, pArg2, true, nullptr, 0);
}
