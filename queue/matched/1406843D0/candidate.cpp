struct Request_1406843D0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406843D0
{
    Request_1406843D0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_140523940;
struct Registry_140523940
{
    Pool_140523940& sub_0000000140520DE0();   // 0x0000000140520DE0
};
void sub_000000014068B800(void** ppFound, Visit_1406843D0* pVisit);   // 0x000000014068B800

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406843D0
void sub_00000001406843D0(Request_1406843D0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_140523940*)(pRequest->pSource))->sub_0000000140520DE0());
    Visit_1406843D0 tVisit = { pRequest, &pKey };
    sub_000000014068B800(&pFound, &tVisit);
}
