struct Request_1409F45D0;

typedef void (*Callback_1409F45D0)(void* pArg);
void sub_00000001409F45C0(void* pArg);   // 0x00000001409F45C0

struct Table_1409F45D0
{
    void* pfnSlot0;
    void (*pfnSubmit)(void* pQueue, Request_1409F45D0* pRequest, int nPriority, Callback_1409F45D0 pfnDone, void* pReserved, void* pContext);   // 0x08
};

struct Context_1409F45D0
{
    char _pad000[0x98];
    void* pQueue;                   // 0x98
    char _pad0A0[0x240 - 0xA0];
    int nPriority;                  // 0x240
    char _pad244[0x298 - 0x244];
    Table_1409F45D0* pTable;        // 0x298
};

struct Request_1409F45D0
{
    Context_1409F45D0* pContext;    // 0x00
};

// 0x00000001409F45D0
void sub_00000001409F45D0(Request_1409F45D0* pRequest)
{
    Context_1409F45D0* pContext = pRequest->pContext;
    pContext->pTable->pfnSubmit(pContext->pQueue, pRequest, pContext->nPriority, sub_00000001409F45C0, nullptr, pContext);
}
