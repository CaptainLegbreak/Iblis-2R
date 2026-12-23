struct Request_1406F3820
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F3820
{
    Request_1406F3820* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_140592570;
struct Registry_140592570
{
    Pool_140592570& Assure();   // 0x0000000140592570
};
void sub_00000001406FB210(void** ppFound, Visit_1406F3820* pVisit);   // 0x00000001406FB210

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F3820
void sub_00000001406F3820(Request_1406F3820* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_140592570*)(pRequest->pSource))->Assure());
    Visit_1406F3820 tVisit = { pRequest, &pKey };
    sub_00000001406FB210(&pFound, &tVisit);
}
