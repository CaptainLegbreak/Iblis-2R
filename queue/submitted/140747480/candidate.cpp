struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Bytes_140746F30;
struct String_1400357E0;
String_1400357E0* sub_0000000140746F30(String_1400357E0* pResult, const Bytes_140746F30* pBytes);   // 0x0000000140746F30
struct String_1400357E0
{
    explicit String_1400357E0(const Bytes_140746F30& tBytes) { sub_0000000140746F30(this, &tBytes); }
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

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Bytes_140746F30
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};

struct TicketResponse_140747480
{
    unsigned int nHandle;                   // 0x00
    int nResult;                            // 0x04
    int nLength;                            // 0x08
    unsigned char aTicket[0xA00];           // 0x0C
};
struct SteamPlatform_140747480
{
    bool bAnswered;                         // 0x000
    unsigned char aTicket[0x400];           // 0x001
    unsigned int nTicketLength;             // 0x404
    unsigned int nWebTicket;                // 0x408
    TicketCallback tOnTicket;               // 0x410
    char pad418[0x20];
    unsigned char aWebTicket[0xA00];        // 0x438
    int nWebTicketLength;                   // 0xE38
};
// Steam's answer to the request for a web ticket: keeps the ticket and hands the first one, in hex digits, to the waiting caller, or tells it that there is none.
// 0x0000000140747480
void sub_0000000140747480(SteamPlatform_140747480* pThis, const TicketResponse_140747480* pResponse)
{
    if (pResponse->nHandle != pThis->nWebTicket)
        return;
    pThis->bAnswered = true;
    pThis->nWebTicket = 0;
    if (pResponse->nResult != 1 || pResponse->nHandle == 0)
    {
        sub_0000000140B57020("PlatformServices", 4, "<>", 0, "Bad ticket for Web API response result: %d handle: %d", pResponse->nResult, pResponse->nHandle);
        if (pThis->tOnTicket)
        {
            String_1400357E0 tNoTicket;
            pThis->tOnTicket(false, tNoTicket);
            pThis->tOnTicket.Clear();
        }
        return;
    }
    pThis->nWebTicketLength = pResponse->nLength;
    memcpy(pThis->aWebTicket, pResponse->aTicket, pThis->nWebTicketLength);
    if (pThis->tOnTicket)
    {
        const Bytes_140746F30 tBytes = { pThis->aTicket, pThis->nTicketLength };
        String_1400357E0 tTicket(tBytes);
        pThis->tOnTicket(true, tTicket);
        pThis->tOnTicket.Clear();
    }
}
