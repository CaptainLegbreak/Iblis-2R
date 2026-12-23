struct Request_1406F4610
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F4610
{
    Request_1406F4610* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_140594EF0;
struct Registry_140594EF0
{
    Pool_140594EF0& Assure();   // 0x0000000140594EF0
};
void sub_00000001406FB680(void** ppFound, Visit_1406F4610* pVisit);   // 0x00000001406FB680

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F4610
void sub_00000001406F4610(Request_1406F4610* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_140594EF0*)(pRequest->pSource))->Assure());
    Visit_1406F4610 tVisit = { pRequest, &pKey };
    sub_00000001406FB680(&pFound, &tVisit);
}
