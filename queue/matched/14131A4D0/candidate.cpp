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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Handle_141298DA0
{
    unsigned long long* Restart();   // 0x0000000141298DA0
};

struct Connection_14131A4D0
{
    char pad000[0x148];
    char* pTimer;                           // 0x148
};

struct RefCount_14131A4D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                     // 0x10
    virtual void DeleteThis();                  // 0x18
    int nUses;                                  // 0x08
    long volatile nWeaks;                       // 0x0C
};

// A response: its connection, the weak reference to whoever waits on it, and whether it has been started.
struct Stream_1413147B0
{
    Connection_14131A4D0* pConnection;      // 0x00
    void* pTarget;                          // 0x08
    RefCount_14131A4D0* pRep;               // 0x10
    char _unk0x18[8];
    bool bReady;                            // 0x20
};

struct Desc_141314650
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_141314650() { fScale = 1.0f; pSecond = 0; pFirst = 0; nStride = 8; }
};

struct Range_1413146C0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
};

void SendHeaders(Stream_1413147B0* pObject, int nKind, Desc_141314650* pDesc);   // 0x00000001413144C0
void sub_0000000140084B00(Desc_141314650* pDesc);   // 0x0000000140084B00
// iblis: differs the hash table's destructor: only the table is passed here
void sub_00000001413146C0(Stream_1413147B0* pObject, Range_1413146C0* pRange);   // 0x00000001413146C0
struct Owner_141314730;
void sub_0000000141314730(Owner_141314730* pOwner);   // 0x0000000141314730
// iblis: differs the response, whose weak reference it locks

struct Request_14131A4D0
{
    char pad00[0x10];
    Stream_1413147B0 tResponse;             // 0x10
};

// Finishes the request: restarts the connection's idle timer, answers 204 "No Content" when nothing was sent, tells
// whoever waits, then drops the weak reference.
// 0x000000014131A4D0
void sub_000000014131A4D0(Request_14131A4D0* pThis)
{
    Stream_1413147B0* pResponse = &pThis->tResponse;
    if (char* pTimer = pResponse->pConnection->pTimer)
        reinterpret_cast<Handle_141298DA0*>(pTimer + 0xC0)->Restart();
    if (!pResponse->bReady)
    {
        String_1400357E0 tText;
        sub_000000014005CDB0(&tText, "No Content", 10);
        Desc_141314650 desc;
        SendHeaders(pResponse, 0xCC, &desc);
        sub_0000000140084B00(&desc);
        sub_00000001413146C0(pResponse, reinterpret_cast<Range_1413146C0*>(&tText));
    }
    sub_0000000141314730(reinterpret_cast<Owner_141314730*>(pResponse));
    if (RefCount_14131A4D0* pRep = pResponse->pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
}
