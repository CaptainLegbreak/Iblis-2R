struct Link_140B3EBB0;
struct Request_140B4C6C0
{
    char aUnk00[0x10];
    Link_140B3EBB0* pContext;     // 0x10
    char aUnk18[0x28];
    unsigned char nState;            // 0x40
    char aUnk41[0x67];
    void* pPending;                  // 0xA8
    void* pActive;                   // 0xB0
};

void sub_0000000140B2DC00(Link_140B3EBB0* pContext, void* pActive);   // 0x0000000140B2DC00
bool sub_0000000140B34810(void* pQueue, void* pPending);   // 0x0000000140B34810
void sub_0000000140B4C4F0(Request_140B4C6C0* pRequest, unsigned char nState);   // 0x0000000140B4C4F0

// Winds a request down unless it is already finished (state 3): an idle request goes straight to state 2, an active
// one first releases its active work and tries to drop its pending entry from the context's queue, and moves to
// state 2 once neither remains.
// 0x0000000140B4C6C0
void sub_0000000140B4C6C0(Request_140B4C6C0* pThis)
{
    unsigned char nState = pThis->nState;
    if (nState == 3)
        return;
    if (nState)
    {
        sub_0000000140B2DC00(pThis->pContext, pThis->pActive);
        if (sub_0000000140B34810(reinterpret_cast<char*>(pThis->pContext) + 0x338, pThis->pPending))
            pThis->pPending = 0;
        else if (pThis->pPending)
            return;
        if (pThis->pActive)
            return;
    }
    sub_0000000140B4C4F0(pThis, 2);
}
