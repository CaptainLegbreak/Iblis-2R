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
    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct TicketCallbackBase
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const bool& bOk, const String_1400357E0& tTicket);
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct TicketCallback
{
    unsigned long long nValue;

    TicketCallbackBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (TicketCallbackBase*)(nValue & ~1ull) : (TicketCallbackBase*)this;
    }
    explicit operator bool() { return Get() != nullptr; }
    void operator()(const bool& bOk, const String_1400357E0& tTicket) { Get()->Invoke(bOk, tTicket); }
    void Clear()
    {
        TicketCallbackBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct SteamUser_140747040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual unsigned int GetAuthTicketForWebApi(const char* szIdentity);
};

struct Context_1401203D0
{
    void* pUser;
};
struct sub_0000000140746EF0_Client
{
    char aUnknown00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};
extern sub_0000000140746EF0_Client* g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

// The Steam client's context, or an empty one without the client.
static __forceinline Context_1401203D0* GetContext()
{
    if (g_0000000141E51BB0)
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = g_0000000141E51BB0->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct TicketResponse_140747040
{
    unsigned int nHandle;                   // 0x00
    int nResult;                            // 0x04
};

struct SteamPlatform_140747040
{
    unsigned int nTicket;                   // 0x000
    TicketCallback tOnTicket;               // 0x008
};

// Steam's answer to a ticket request: asks for the web ticket next, or tells the waiting caller that it failed.
// 0x0000000140747040
void sub_0000000140747040(char* pCallback, const TicketResponse_140747040* pResponse)
{
    SteamPlatform_140747040* pThis = (SteamPlatform_140747040*)(pCallback - 0xA38);
    if (pResponse->nHandle != pThis->nTicket)
        return;
    if (pResponse->nResult != 1 || pResponse->nHandle == 0)
    {
        sub_0000000140B57020("PlatformServices", 4, "<>", 0, "Bad auth ticket response result: %d handle: %d", pResponse->nResult, pResponse->nHandle);
        if (pThis->tOnTicket)
        {
            String_1400357E0 tNoTicket;
            pThis->tOnTicket(false, tNoTicket);
            pThis->tOnTicket.Clear();
        }
        return;
    }
    pThis->nTicket = ((SteamUser_140747040*)GetContext()->pUser)->GetAuthTicketForWebApi("rclient");
}
