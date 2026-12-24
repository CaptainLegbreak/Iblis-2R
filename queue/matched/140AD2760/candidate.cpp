struct Tact_140AB3C20;
struct Request_140AD2760
{
    char aUnk00[0x10];
    Tact_140AB3C20* pContext;     // 0x10
    char aUnk18[0x28];
    unsigned char nState;            // 0x40
    char aUnk41[0x67];
    void* pPending;                  // 0xA8
    void* pActive;                   // 0xB0
};

void sub_0000000140AB3C20(Tact_140AB3C20* pTact, long long nOp);   // 0x0000000140AB3C20
struct Manager_140ABA850;
struct Item_140ABA850;
bool sub_0000000140ABA850(Manager_140ABA850* pManager, Item_140ABA850* pItem);   // 0x0000000140ABA850
void sub_0000000140AD2590(Request_140AD2760* pRequest, unsigned char nState);   // 0x0000000140AD2590

// Winds a request down unless it is already finished (state 3): an idle request goes straight to state 2, an active
// one first releases its active work and tries to drop its pending entry from the context's queue, and moves to
// state 2 once neither remains.
// 0x0000000140AD2760
void sub_0000000140AD2760(Request_140AD2760* pThis)
{
    unsigned char nState = pThis->nState;
    if (nState == 3)
        return;
    if (nState)
    {
        sub_0000000140AB3C20(pThis->pContext, (long long)pThis->pActive);
        if (sub_0000000140ABA850((Manager_140ABA850*)(reinterpret_cast<char*>(pThis->pContext) + 0x338), (Item_140ABA850*)pThis->pPending))
            pThis->pPending = 0;
        else if (pThis->pPending)
            return;
        if (pThis->pActive)
            return;
    }
    sub_0000000140AD2590(pThis, 2);
}
