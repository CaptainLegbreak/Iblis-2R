// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Lock_1412ED440
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412ED440
{
    Lock_1412ED440* p;

    Guard_1412ED440(Lock_1412ED440* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412ED440() { p->Leave(); }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Address_1412BF430
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                     // 0x34

    Address_1412BF430& operator=(Address_1412BF430&& t)
    {
        nKind = t.nKind;
        reinterpret_cast<String_14007A040&>(tText).MoveFrom(reinterpret_cast<String_14007A040&>(t.tText));
        n30 = t.n30;
        nPort = t.nPort;
        return *this;
    }
};
struct Host_1412BF8B0
{
    unsigned int GetAddress();   // 0x00000001412BF8B0
};
struct Object_141310500
{
    Address_1412BF430 Describe();   // 0x0000000141310500
};
struct Span_1412ED5E0
{
    const void* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    Span_1412ED5E0(const void* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct Handler_1412ED5E0;
bool sub_0000000141312BE0(Handler_1412ED5E0* pHandler, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const Span_1412ED5E0* pData);   // 0x0000000141312BE0
struct Service_1412ED440
{
    char unk0x00[0x20];
    Lock_1412ED440* pLock;                 // 0x20
    char unk0x28[0x68 - 0x28];
    char aHandler[0x240 - 0x68];            // 0x68
    bool b240;                              // 0x240
    bool b241;                              // 0x241
    void* p248;                             // 0x248
    char unk0x250[0x268 - 0x250];
    Object_141310500* pRelay;               // 0x268
    void* p270;                             // 0x270
    Address_1412BF430 tAddress;             // 0x278
};

inline bool Send_1412ED440(Service_1412ED440* pService, int nIPv4, unsigned short nPort, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    return sub_0000000141312BE0(reinterpret_cast<Handler_1412ED5E0*>(pService->aHandler), nIPv4, nPort, nFlags, nChannel, &(const Span_1412ED5E0&)Span_1412ED5E0(pData, nSize));
}

// Sends data on a channel, through the relay when there is one and otherwise directly.
// 0x00000001412ED440
bool sub_00000001412ED440(Service_1412ED440* pService, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    Guard_1412ED440 tGuard(pService->pLock);
    if (!pService->p248 || pService->b241 || pService->b240)
        return false;
    if (pService->pRelay)
    {
        if (pService->tAddress.nKind != 2)
            pService->tAddress = pService->pRelay->Describe();
        unsigned short nPort = pService->tAddress.nPort;
        if (sub_0000000141312BE0(reinterpret_cast<Handler_1412ED5E0*>(pService->aHandler), reinterpret_cast<Host_1412BF8B0&>(pService->tAddress).GetAddress(), nPort, nFlags, nChannel, &(const Span_1412ED5E0&)Span_1412ED5E0(pData, nSize)))
            return true;
    }
    return sub_0000000141312BE0(reinterpret_cast<Handler_1412ED5E0*>(pService->aHandler), 0, 0, nFlags, nChannel, &(const Span_1412ED5E0&)Span_1412ED5E0(pData, nSize));
}
