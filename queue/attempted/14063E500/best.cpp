struct Pair_14063E500
{
    void* pFirst;
    void* pSecond;
};

struct Query_14063E500
{
    int n00;                                // 0x00
    int nTypeId;                            // 0x04
    Pair_14063E500 tPair;                   // 0x08

    Query_14063E500() : n00(0), nTypeId(0), tPair() {}
};

struct Handler_14063E500;
typedef void* (*HandlerFn_14063E500)(int nOperation, Handler_14063E500* pHandler, Query_14063E500* pQuery);
struct Handler_14063E500
{
    HandlerFn_14063E500 pfnHandle;          // 0x00
};

int sub_0000000140641D90();   // 0x0000000140641D90
void* sub_00000001405C1770(void* pTarget, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001405C1770

// Asks the handler for its type (operation 8); when it is the expected one, fetches its target (operation 4) and
// passes it on.
// 0x000000014063E500
void* sub_000000014063E500(Handler_14063E500* pHandler, void* pArg1, void* pArg2, void* pArg3)
{
    void* pTarget = 0;
    Query_14063E500 tQuery;
    pHandler->pfnHandle(8, pHandler, &tQuery);
    sub_0000000140641D90();
    if (tQuery.nTypeId == sub_0000000140641D90())
    {
        HandlerFn_14063E500 pfnHandle = pHandler->pfnHandle;
        pTarget = pfnHandle(4, pHandler, 0);
    }
    return sub_00000001405C1770(pTarget, pArg1, pArg2, pArg3);
}
