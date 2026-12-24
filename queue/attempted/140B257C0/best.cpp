// Feeds input to a stream: in the raw-copy mode it consumes up to the bytes remaining, otherwise hands off to the general path.
struct State_140B257C0
{
    int nMode;                              // 0x00
    unsigned int nRemaining;                // 0x04
    const unsigned char* pInput;            // 0x08
    unsigned int nAvailable;                // 0x10
};

struct Stream_140B257C0
{
    char aUnk00[0x10];
    State_140B257C0 tState;                 // 0x10
};

int sub_0000000140B253F0(void* pThis, const unsigned char** ppInput, State_140B257C0* pState, int nFlags);   // 0x0000000140B253F0
int sub_0000000140B25490(void* pThis, Stream_140B257C0* pStream, int nFlush);   // 0x0000000140B25490

// 0x0000000140B257C0
int sub_0000000140B257C0(void* pThis, Stream_140B257C0* pStream, const unsigned char* pInput, unsigned int nAvailable)
{
    State_140B257C0* pState = &pStream->tState;
    pState->pInput = pInput;
    pState->nAvailable = nAvailable;
    if (pState->nMode != 3)
        return sub_0000000140B25490(pThis, pStream, 2);
    unsigned int nRemaining = pState->nRemaining;
    unsigned int nCopy = nAvailable >= nRemaining ? nRemaining : nAvailable;
    pState->nRemaining = nRemaining - nCopy;
    pState->nAvailable -= nCopy;
    pState->pInput += nCopy;
    int nFlags = 0;
    if (pState->nAvailable != 0)
        nFlags = 0x17;
    else if (pState->nRemaining != 0)
    {
        pState->nMode = 3;
        return 0;
    }
    return sub_0000000140B253F0(pThis, &pState->pInput, pState, nFlags);
}
