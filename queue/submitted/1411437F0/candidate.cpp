struct Elem_1411437F0
{
    char data[0x28];
};

struct Span_1411437F0
{
    const Elem_1411437F0* pData;            // 0x00
    unsigned long long nCount;              // 0x08
};

struct Vector_1411437F0
{
    Elem_1411437F0* pFirst;
    Elem_1411437F0* pLast;
    Elem_1411437F0* pEnd;
    void Construct(const Elem_1411437F0* pBegin, const Elem_1411437F0* pFinish);   // 0x00000001406818C0
    Vector_1411437F0(const Elem_1411437F0* pBegin, const Elem_1411437F0* pFinish) : pFirst(0), pLast(0), pEnd(0)
    {
        Construct(pBegin, pFinish);
    }
};

typedef void (*Callback_1411437F0)(void* pContext, unsigned int nKey, void* pArg, const Vector_1411437F0& tItems, void* pState);

struct Dispatcher_1411437F0
{
    char _unk0x00[0x8];
    Callback_1411437F0 pfnCallback;         // 0x08
    char tState[0x40];                      // 0x10
    void* pContext;                         // 0x50
};

// Copies the span into a vector and hands it to the stored callback with its context and state.
// 0x00000001411437F0
void sub_00000001411437F0(Dispatcher_1411437F0* pThis, const unsigned int* pKey, void* pArg, const Span_1411437F0* pSpan)
{
    void* pContext = pThis->pContext;
    Callback_1411437F0 pfnCallback = pThis->pfnCallback;
    pfnCallback(pContext, *pKey, pArg, Vector_1411437F0(pSpan->pData, pSpan->pData + pSpan->nCount), pThis->tState);
}
