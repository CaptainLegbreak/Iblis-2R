struct Request_1406851B0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406851B0
{
    Request_1406851B0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_1404CCF20;
struct Registry_1404CCF20
{
    Pool_1404CCF20& Assure();   // 0x00000001404CCF20
};
void sub_000000014068BC90(void** ppFound, Visit_1406851B0* pVisit);   // 0x000000014068BC90

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406851B0
void sub_00000001406851B0(Request_1406851B0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_1404CCF20*)(pRequest->pSource))->Assure());
    Visit_1406851B0 tVisit = { pRequest, &pKey };
    sub_000000014068BC90(&pFound, &tVisit);
}
