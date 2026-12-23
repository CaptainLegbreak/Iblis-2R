struct Request_1406F4DE0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F4DE0
{
    Request_1406F4DE0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_14053B7C0;
struct Registry_14053B7C0
{
    Pool_14053B7C0& Assure();   // 0x000000014053B7C0
};
void sub_00000001406FB8C0(void** ppFound, Visit_1406F4DE0* pVisit);   // 0x00000001406FB8C0

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F4DE0
void sub_00000001406F4DE0(Request_1406F4DE0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_14053B7C0*)(pRequest->pSource))->Assure());
    Visit_1406F4DE0 tVisit = { pRequest, &pKey };
    sub_00000001406FB8C0(&pFound, &tVisit);
}
