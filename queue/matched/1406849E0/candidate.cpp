struct Request_1406849E0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406849E0
{
    Request_1406849E0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_1405265C0;
struct Registry_1405265C0
{
    Pool_1405265C0& Assure();   // 0x00000001405265C0
};
void sub_000000014068BA50(void** ppFound, Visit_1406849E0* pVisit);   // 0x000000014068BA50

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406849E0
void sub_00000001406849E0(Request_1406849E0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_1405265C0*)(pRequest->pSource))->Assure());
    Visit_1406849E0 tVisit = { pRequest, &pKey };
    sub_000000014068BA50(&pFound, &tVisit);
}
