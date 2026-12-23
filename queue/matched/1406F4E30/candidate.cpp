struct Request_1406F4E30
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F4E30
{
    Request_1406F4E30* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_14053C300;
struct Registry_14053C300
{
    Pool_14053C300& Assure();   // 0x000000014053C300
};
void sub_00000001406FBB10(void** ppFound, Visit_1406F4E30* pVisit);   // 0x00000001406FBB10

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F4E30
void sub_00000001406F4E30(Request_1406F4E30* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_14053C300*)(pRequest->pSource))->Assure());
    Visit_1406F4E30 tVisit = { pRequest, &pKey };
    sub_00000001406FBB10(&pFound, &tVisit);
}
