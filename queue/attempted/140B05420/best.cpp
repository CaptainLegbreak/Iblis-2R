typedef int (*Callback_140B05420)(void* pUser, int nArg1, int nArg2);

struct State_140B05420
{
    char pad00[0x1C];
    unsigned int nFlags;            // 0x1C
    char pad20[0x10];
    Callback_140B05420 pfnFlush;    // 0x30
    char pad38[0x8];
    void* pUser;                    // 0x40
    char pad48[0x38];
    int nPending;                   // 0x80
    char pad84[0x4];
    void* p88;                      // 0x88
    void* p90;                      // 0x90
    char pad98[0x8];
    void* pA0;                      // 0xA0
    void* pA8;                      // 0xA8
    void* pB0;                      // 0xB0
    char padB8[0x100];
    long long n1B8;                 // 0x1B8
};

// Flushes pending output through the callback; resets the pending state when nothing is left.
// 0x0000000140B05420
int sub_0000000140B05420(State_140B05420* pState)
{
    int nKeep = (pState->nFlags & 2) * 2;
    pState->pA0 = 0;
    pState->pA8 = 0;
    pState->pB0 = 0;
    int nResult = 0;
    if (pState->nPending > nKeep)
    {
        nResult = 2;
        if (!pState->pfnFlush)
            goto done;
        nResult = pState->pfnFlush(pState->pUser, 0, 0);
        if (nResult == -1)
        {
            nResult = 2;
            goto done;
        }
        if (nResult != 0)
        {
            if (nResult != 1 && nResult != 2)
                nResult = 1;
            goto done;
        }
    }
    pState->nPending = nKeep;
    pState->p88 = 0;
    pState->p90 = 0;
done:
    pState->n1B8 = 1;
    return nResult;
}
