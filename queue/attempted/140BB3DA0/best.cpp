// Refreshes and returns the subsystem's state. States 6 and 7 are final; without a context the state is 0. When
// active: 4 if the queue has work, 3 while the context is busy, else 1 or 2 by the context's count. When inactive:
// 5 when the context reports it, 0 otherwise, or unchanged when it reports nothing.
void* sub_0000000140BB4DA0(void* pQueue);   // 0x0000000140BB4DA0

struct Context_0000000140BB3DA0
{
    char pad000000[0x508188];
    int n508188;                            // 0x508188
    char pad50818C[0x0C];
    int n508198;                            // 0x508198
    int n50819C;                            // 0x50819C
    char pad5081A0[0x398];
    int n508538;                            // 0x508538
};

struct Subsystem_0000000140BB3DA0
{
    int nState;                             // 0x00
    bool bActive;                           // 0x04
    char pad05[0x13];
    Context_0000000140BB3DA0* pContext;     // 0x18
};

static __forceinline bool IsBusy_0000000140BB3DA0(const Context_0000000140BB3DA0* pContext)
{
    if (!pContext)
        return false;
    switch (pContext->n508538)
    {
    case 1:
    case 2:
    case 3:
        return true;
    }
    return false;
}

// 0x0000000140BB3DA0
int sub_0000000140BB3DA0(void* pSubsystem)
{
    Subsystem_0000000140BB3DA0* pThis = static_cast<Subsystem_0000000140BB3DA0*>(pSubsystem);
    int nState = pThis->nState;
    if (nState == 6 || nState == 7)
        return nState;
    if (!pThis->pContext)
        return pThis->nState = 0;
    if (pThis->bActive)
    {
        if (sub_0000000140BB4DA0(pThis))
            return pThis->nState = 4;
        if (IsBusy_0000000140BB3DA0(pThis->pContext))
            return pThis->nState = 3;
        if (pThis->pContext->n508188 >= 1)
            return pThis->nState = 1;
        return pThis->nState = 2;
    }
    int nReport = pThis->pContext->n50819C;
    if (nReport)
    {
        int nValue = pThis->pContext->n508198;
        if (nValue == 5 && nReport == 1)
            return pThis->nState = nValue;
        pThis->nState = 0;
    }
    return pThis->nState;
}
