struct Request_140685200
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_140685200
{
    Request_140685200* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_1404CDA60;
struct Registry_1404CDA60
{
    Pool_1404CDA60& Assure();   // 0x00000001404CDA60
};
void sub_000000014068BEE0(void** ppFound, Visit_140685200* pVisit);   // 0x000000014068BEE0

// Looks the source up, then visits the result with the request and its key.
// 0x0000000140685200
void sub_0000000140685200(Request_140685200* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_1404CDA60*)(pRequest->pSource))->Assure());
    Visit_140685200 tVisit = { pRequest, &pKey };
    sub_000000014068BEE0(&pFound, &tVisit);
}
