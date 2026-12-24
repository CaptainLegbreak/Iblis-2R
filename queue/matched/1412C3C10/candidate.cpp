// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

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

// A counted pointer that doesn't keep its object alive.
struct Weak_1412BD730
{
    void* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412BD730() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412BD730(const Weak_1412BD730& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412BD730()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Address_1412C3C10
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412C3C10() : nKind(0), nIPv4(0), nPort(0) {}
    Address_1412C3C10(const Address_1412C3C10& t) : nKind(t.nKind), tText(t.tText), nIPv4(t.nIPv4), nPort(t.nPort) {}
};
struct Connection_1412BD730
{
    const void* pVtbl;                      // 0x000
    char a[0x2F0];                          // 0x008

    Connection_1412BD730(void* pLoop, Weak_1412BD730 tClient);   // 0x00000001412BD730
};
extern const void* g_000000014170C9E0[];   // 0x000000014170C9E0
struct Client_1412C3C10
{
    const void* pVtbl;                      // 0x000
    void* p08;                              // 0x008
    void* p10;                              // 0x010
    void* pLoop;                            // 0x018
    void* p20;                              // 0x020
    Weak_1412BD730 tListener;              // 0x028
    Address_1412C3C10 tHost;               // 0x038
    Address_1412C3C10 tLocal;              // 0x070
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    bool bB8;                               // 0x0B8
    Connection_1412BD730 tConnection;             // 0x0C0

    __forceinline Client_1412C3C10(void* pTheLoop, void* pThe20, Address_1412C3C10 tTheHost, Address_1412C3C10 tTheLocal, Weak_1412BD730 tTheListener)
        : pVtbl(g_000000014170C9E0), p08(nullptr), p10(nullptr), pLoop(pTheLoop), p20(pThe20), tListener(tTheListener), tHost(tTheHost), tLocal(tTheLocal), pA8(nullptr), pB0(nullptr), bB8(false), tConnection(pTheLoop, tTheListener)
    {
    }
};
struct RefBase_1412C3C10
{
    virtual void Destroy();   // 0x00000001400786B0

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_1412C3C10() : nUses(1), nWeaks(1) {}
};
// The counts and the client in one piece of memory.
struct Block_1412C3C10 : RefBase_1412C3C10
{
    Client_1412C3C10 tClient;              // 0x10

    Block_1412C3C10(void* pLoop, void* p20, const Address_1412C3C10& tHost, const Address_1412C3C10& tLocal, const Weak_1412BD730& tListener);
    void Destroy() override;   // 0x00000001400786B0
};

// Makes the counted client for an address.
// 0x00000001412C3C10
Block_1412C3C10::Block_1412C3C10(void* pLoop, void* p20, const Address_1412C3C10& tHost, const Address_1412C3C10& tLocal, const Weak_1412BD730& tListener)
    : tClient(pLoop, p20, tHost, tLocal, tListener)
{
}
