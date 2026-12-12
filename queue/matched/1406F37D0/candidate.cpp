struct Request_1406F37D0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_1406F37D0
{
    Request_1406F37D0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

void* sub_0000000140592780(void* pSource);   // 0x0000000140592780
void sub_00000001406FAFF0(void** ppFound, Visit_1406F37D0* pVisit);   // 0x00000001406FAFF0

// Looks the source up, then visits the result with the request and its key.
// 0x00000001406F37D0
void sub_00000001406F37D0(Request_1406F37D0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = sub_0000000140592780(pRequest->pSource);
    Visit_1406F37D0 tVisit = { pRequest, &pKey };
    sub_00000001406FAFF0(&pFound, &tVisit);
}
