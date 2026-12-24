struct Elem_1410BF1B0
{
    char data[0x28];
};

struct Span_1410BF1B0
{
    const Elem_1410BF1B0* pData;            // 0x00
    unsigned long long nCount;              // 0x08
};

struct Vector_1410BF1B0
{
    Elem_1410BF1B0* pFirst;
    Elem_1410BF1B0* pLast;
    Elem_1410BF1B0* pEnd;
    void Construct(const Elem_1410BF1B0* pBegin, const Elem_1410BF1B0* pFinish);   // 0x0000000140611F10
    Vector_1410BF1B0(const Elem_1410BF1B0* pBegin, const Elem_1410BF1B0* pFinish) : pFirst(0), pLast(0), pEnd(0)
    {
        Construct(pBegin, pFinish);
    }
};

typedef void (*Callback_1410BF1B0)(void* pContext, unsigned int nKey, void* pArg, const Vector_1410BF1B0& tItems, void* pState);

struct Dispatcher_1410BF1B0
{
    char _unk0x00[0x8];
    Callback_1410BF1B0 pfnCallback;         // 0x08
    char tState[0x40];                      // 0x10
    void* pContext;                         // 0x50
};

// Copies the span into a vector and hands it to the stored callback with its context and state.
// 0x00000001410BF1B0
void sub_00000001410BF1B0(Dispatcher_1410BF1B0* pThis, const unsigned int* pKey, void* pArg, const Span_1410BF1B0* pSpan)
{
    void* pContext = pThis->pContext;
    Callback_1410BF1B0 pfnCallback = pThis->pfnCallback;
    pfnCallback(pContext, *pKey, pArg, Vector_1410BF1B0(pSpan->pData, pSpan->pData + pSpan->nCount), pThis->tState);
}
