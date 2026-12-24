struct Request_140683BF0
{
    void* pSource;   // 0x00
    char pad08[0x8];
    void* pKey;      // 0x10
};

struct Visit_140683BF0
{
    Request_140683BF0* pRequest;   // 0x00
    void** ppKey;           // 0x08
};

struct Pool_140523BE0;
struct Registry_140523BE0
{
    Pool_140523BE0& Assure();   // 0x0000000140523BE0
};
void sub_000000014068B5E0(void** ppFound, Visit_140683BF0* pVisit);   // 0x000000014068B5E0

// Looks the source up, then visits the result with the request and its key.
// 0x0000000140683BF0
void sub_0000000140683BF0(Request_140683BF0* pRequest)
{
    void* pKey = pRequest->pKey;
    void* pFound = (&((Registry_140523BE0*)(pRequest->pSource))->Assure());
    Visit_140683BF0 tVisit = { pRequest, &pKey };
    sub_000000014068B5E0(&pFound, &tVisit);
}
