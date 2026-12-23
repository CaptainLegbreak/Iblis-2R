struct Request_1406F4000
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F4000
{
    Request_1406F4000* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& sub_000000014058F7B0();   // 0x000000014058F7B0
};
void sub_00000001406FB430(void** ppFound, Visit_1406F4000* pVisit);   // 0x00000001406FB430

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F4000
void sub_00000001406F4000(Request_1406F4000* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_1405922D0*)(pRequest->pSource))->sub_000000014058F7B0());
    Visit_1406F4000 tVisit = { pRequest, &pKey };
    sub_00000001406FB430(&pFound, &tVisit);
}
