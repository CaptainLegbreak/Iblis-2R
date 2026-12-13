struct Pair_1401B5020
{
    void* pFirst;
    void* pSecond;
};

struct Query_1401B5020
{
    int n00;                                // 0x00
    int nTypeId;                            // 0x04
    Pair_1401B5020 tPair;                   // 0x08

    Query_1401B5020() : n00(0), nTypeId(0), tPair() {}
};

struct Handler_1401B5020;
typedef void* (*HandlerFn_1401B5020)(int nOperation, Handler_1401B5020* pHandler, Query_1401B5020* pQuery);
struct Handler_1401B5020
{
    HandlerFn_1401B5020 pfnHandle;          // 0x00
};

int sub_00000001401B6100();   // 0x00000001401B6100
void* sub_00000001401B4F60(void* pTarget, void* pArg1, void* pArg2, void* pArg3);   // 0x00000001401B4F60

// Asks the handler for its type (operation 8); when it is the expected one, fetches its target (operation 4) and
// passes it on.
// 0x00000001401B5020
void* sub_00000001401B5020(Handler_1401B5020* pHandler, void* pArg1, void* pArg2, void* pArg3)
{
    void* pTarget = 0;
    Query_1401B5020 tQuery;
    pHandler->pfnHandle(8, pHandler, &tQuery);
    sub_00000001401B6100();
    if (tQuery.nTypeId == sub_00000001401B6100())
    {
        HandlerFn_1401B5020 pfnHandle = pHandler->pfnHandle;
        pTarget = pfnHandle(4, pHandler, 0);
    }
    return sub_00000001401B4F60(pTarget, pArg1, pArg2, pArg3);
}
