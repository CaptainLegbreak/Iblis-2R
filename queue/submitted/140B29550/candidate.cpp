// Asks the source to resolve a value, tells the optional listener whether it worked, and returns an empty range at the value.
struct Range_0000000140B29550
{
    void* pBegin;
    void* pEnd;
};

struct Listener_0000000140B29550
{
    void (*pfnNotify)(int nResult, void* pContext);
    void* pContext;
};

struct Source_0000000140B29550
{
    virtual void Slot0();
    virtual bool Resolve(void* pKey, void** ppValue);

    Range_0000000140B29550 Lookup(void* pKey, void* pValue, void* pUnused, Listener_0000000140B29550* pListener);
};

// 0x0000000140B29550
Range_0000000140B29550 Source_0000000140B29550::Lookup(void* pKey, void* pValue, void* pUnused, Listener_0000000140B29550* pListener)
{
    (void)pUnused;
    bool bResolved = Resolve(pKey, &pValue);
    if (pListener && pListener->pfnNotify)
    {
        pListener->pfnNotify(bResolved ? 1 : 2, pListener->pContext);
    }
    Range_0000000140B29550 tRange;
    tRange.pBegin = pValue;
    tRange.pEnd = pValue;
    return tRange;
}
