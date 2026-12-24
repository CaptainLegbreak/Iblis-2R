// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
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

// A counted pointer that doesn't keep its object alive.
struct Weak_1413441D0
{
    void* pObject;                           // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_1413441D0() : pObject(nullptr), pRep(nullptr) {}
    Weak_1413441D0(const Weak_1413441D0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1413441D0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Address_14134A9F0
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_14134A9F0() : nKind(0), nIPv4(0), nPort(0) {}
    Address_14134A9F0(const Address_14134A9F0& t) : nKind(t.nKind), tText(t.tText), nIPv4(t.nIPv4), nPort(t.nPort) {}
};
struct Connection_1413441D0
{
    const void* pVtbl;                      // 0x000
    char a[0x2F0];                          // 0x008

    Connection_1413441D0(void* pLoop, Weak_1413441D0 tClient);   // 0x00000001413441D0
};
extern const void* g_00000001417F9DB8[];   // 0x00000001417F9DB8
struct Client_14134A9F0
{
    const void* pVtbl;                      // 0x000
    void* p08;                              // 0x008
    void* p10;                              // 0x010
    void* pLoop;                            // 0x018
    void* p20;                              // 0x020
    Weak_1413441D0 tListener;              // 0x028
    Address_14134A9F0 tHost;               // 0x038
    Address_14134A9F0 tLocal;              // 0x070
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    bool bB8;                               // 0x0B8
    Connection_1413441D0 tConnection;             // 0x0C0

    __forceinline Client_14134A9F0(void* pTheLoop, void* pThe20, Address_14134A9F0 tTheHost, Address_14134A9F0 tTheLocal, Weak_1413441D0 tTheListener)
        : pVtbl(g_00000001417F9DB8), p08(nullptr), p10(nullptr), pLoop(pTheLoop), p20(pThe20), tListener(tTheListener), tHost(tTheHost), tLocal(tTheLocal), pA8(nullptr), pB0(nullptr), bB8(false), tConnection(pTheLoop, tTheListener)
    {
    }
};
struct RefBase_14134A9F0
{
    virtual void Destroy();   // 0x00000001400874E0

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_14134A9F0() : nUses(1), nWeaks(1) {}
};
// The counts and the client in one piece of memory.
struct Block_14134A9F0 : RefBase_14134A9F0
{
    Client_14134A9F0 tClient;              // 0x10

    Block_14134A9F0(void* pLoop, void* p20, const Address_14134A9F0& tHost, const Address_14134A9F0& tLocal, const Weak_1413441D0& tListener);
    void Destroy() override;   // 0x00000001400874E0
};

// Makes the counted client for an address.
// 0x000000014134A9F0
Block_14134A9F0::Block_14134A9F0(void* pLoop, void* p20, const Address_14134A9F0& tHost, const Address_14134A9F0& tLocal, const Weak_1413441D0& tListener)
    : tClient(pLoop, p20, tHost, tLocal, tListener)
{
}
