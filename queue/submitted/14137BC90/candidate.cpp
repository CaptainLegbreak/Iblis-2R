// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Lock_14137BC90
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_14137BC90
{
    Lock_14137BC90* p;

    Guard_14137BC90(Lock_14137BC90* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_14137BC90() { p->Leave(); }
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Address_141346120
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                     // 0x34

    Address_141346120& operator=(Address_141346120&& t)
    {
        nKind = t.nKind;
        reinterpret_cast<String_140088E90&>(tText).MoveFrom(reinterpret_cast<String_140088E90&>(t.tText));
        n30 = t.n30;
        nPort = t.nPort;
        return *this;
    }
};
struct Host_1413465A0
{
    unsigned int GetAddress();   // 0x00000001413465A0
};
struct Object_14139F360
{
    Address_141346120 Describe();   // 0x000000014139F360
};
struct Span_14137BE30
{
    const void* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    Span_14137BE30(const void* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct Handler_14137BE30;
bool sub_00000001413A1A50(Handler_14137BE30* pHandler, int nId, unsigned short nType, int nFlags, unsigned short nChannel, const Span_14137BE30* pData);   // 0x00000001413A1A50
struct Service_14137BC90
{
    char unk0x00[0x20];
    Lock_14137BC90* pLock;                 // 0x20
    char unk0x28[0x68 - 0x28];
    char aHandler[0x240 - 0x68];            // 0x68
    bool b240;                              // 0x240
    bool b241;                              // 0x241
    void* p248;                             // 0x248
    char unk0x250[0x268 - 0x250];
    Object_14139F360* pRelay;               // 0x268
    void* p270;                             // 0x270
    Address_141346120 tAddress;             // 0x278
};

inline bool Send_14137BC90(Service_14137BC90* pService, int nIPv4, unsigned short nPort, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    return sub_00000001413A1A50(reinterpret_cast<Handler_14137BE30*>(pService->aHandler), nIPv4, nPort, nFlags, nChannel, &(const Span_14137BE30&)Span_14137BE30(pData, nSize));
}

// Sends data on a channel, through the relay when there is one and otherwise directly.
// 0x000000014137BC90
bool sub_000000014137BC90(Service_14137BC90* pService, int nFlags, unsigned short nChannel, const void* pData, unsigned long long nSize)
{
    Guard_14137BC90 tGuard(pService->pLock);
    if (!pService->p248 || pService->b241 || pService->b240)
        return false;
    if (pService->pRelay)
    {
        if (pService->tAddress.nKind != 2)
            pService->tAddress = pService->pRelay->Describe();
        unsigned short nPort = pService->tAddress.nPort;
        if (sub_00000001413A1A50(reinterpret_cast<Handler_14137BE30*>(pService->aHandler), reinterpret_cast<Host_1413465A0&>(pService->tAddress).GetAddress(), nPort, nFlags, nChannel, &(const Span_14137BE30&)Span_14137BE30(pData, nSize)))
            return true;
    }
    return sub_00000001413A1A50(reinterpret_cast<Handler_14137BE30*>(pService->aHandler), 0, 0, nFlags, nChannel, &(const Span_14137BE30&)Span_14137BE30(pData, nSize));
}
