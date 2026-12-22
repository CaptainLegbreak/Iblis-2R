extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Handle_14131F350
{
    unsigned long long* Restart();   // 0x000000014131F350
};

struct Connection_1413A9210
{
    char pad000[0x148];
    char* pTimer;                           // 0x148
};

struct RefCount_1413A9210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                     // 0x10
    virtual void DeleteThis();                  // 0x18
    int nUses;                                  // 0x08
    long volatile nWeaks;                       // 0x0C
};

// A response: its connection, the weak reference to whoever waits on it, and whether it has been started.
struct Object_1413A3390
{
    Connection_1413A9210* pConnection;      // 0x00
    void* pTarget;                          // 0x08
    RefCount_1413A9210* pRep;               // 0x10
    char _unk0x18[8];
    bool bReady;                            // 0x20
};

struct Desc_1413A3390
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_1413A3390() { fScale = 1.0f; pSecond = 0; pFirst = 0; nStride = 8; }
};

struct Range_1413A3400
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
};

void sub_00000001413A3200(Object_1413A3390* pObject, int nKind, Desc_1413A3390* pDesc);   // 0x00000001413A3200
void sub_0000000140095510(Desc_1413A3390* pDesc);   // 0x0000000140095510
// iblis: differs the hash table's destructor: only the table is passed here
void sub_00000001413A3400(Object_1413A3390* pObject, Range_1413A3400* pRange);   // 0x00000001413A3400
struct Owner_1413A3470;
void sub_00000001413A3470(Owner_1413A3470* pOwner);   // 0x00000001413A3470
// iblis: differs the response, whose weak reference it locks

struct Request_1413A9210
{
    char pad00[0x10];
    Object_1413A3390 tResponse;             // 0x10
};

// Finishes the request: restarts the connection's idle timer, answers 204 "No Content" when nothing was sent, tells
// whoever waits, then drops the weak reference.
// 0x00000001413A9210
void sub_00000001413A9210(Request_1413A9210* pThis)
{
    Object_1413A3390* pResponse = &pThis->tResponse;
    if (char* pTimer = pResponse->pConnection->pTimer)
        reinterpret_cast<Handle_14131F350*>(pTimer + 0xC0)->Restart();
    if (!pResponse->bReady)
    {
        String_140035890 tText;
        sub_000000014005CDA0(&tText, "No Content", 10);
        Desc_1413A3390 desc;
        sub_00000001413A3200(pResponse, 0xCC, &desc);
        sub_0000000140095510(&desc);
        sub_00000001413A3400(pResponse, reinterpret_cast<Range_1413A3400*>(&tText));
    }
    sub_00000001413A3470(reinterpret_cast<Owner_1413A3470*>(pResponse));
    if (RefCount_1413A9210* pRep = pResponse->pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
}
