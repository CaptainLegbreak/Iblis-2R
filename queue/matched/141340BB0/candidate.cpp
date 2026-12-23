struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

// A network address: its kind (2: a host's text and port), the text, the IPv4 address and the port.
struct Address_13463A0
{
    unsigned int nKind;                     // 0x00
    String_140035890 tName;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34
};

// A counted pointer that doesn't keep its object alive.
struct Weak_141340BB0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_141340BB0(const Weak_141340BB0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_141340BB0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

extern const char g_00000001417F9658[];   // 0x00000001417F9658
extern const char g_00000001417F9700[];   // 0x00000001417F9700
extern const char g_00000001417F9680[];   // 0x00000001417F9680

struct Object_14081D670;
Object_14081D670* sub_000000014081D670(void* pArg0, void* pArg1);   // 0x000000014081D670

class Owner_1413403D0
{
public:
    Owner_1413403D0();   // 0x00000001413403D0

    char unk0x00[0xA0];
    void* pShared;                          // 0xA0
    char unk0xA8[8];
};

struct Raw_141340BB0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08
};
struct Holder_141340BB0
{
    Raw_141340BB0 t;                       // 0x00

    Holder_141340BB0(const Weak_141340BB0& tFrom)
    {
        Weak_141340BB0 tCopy(tFrom);
        t.pObject = tCopy.pObject;
        t.pRep = tCopy.pRep;
        if (t.pRep)
            t.pRep->AddWeak();
    }
};
struct Base_141340BB0
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl08;                    // 0x08
    Object_14081D670* pHandle;              // 0x10
    Holder_141340BB0 tContext;              // 0x18

    Base_141340BB0(const Weak_141340BB0& t) : pVtbl(g_00000001417F9658), tContext(t) {}
};

struct Socket_141340BB0 : Base_141340BB0
{
    Weak_141340BB0 tOwner;                  // 0x28
    Address_13463A0 tAddress;               // 0x38
    Owner_1413403D0 tQueue;                 // 0x70
    bool bClosed;                           // 0x120

    Socket_141340BB0(Address_13463A0 tAddress, Weak_141340BB0 tContext);
    void sub_0000000141340ED0(Address_13463A0 tAddress);   // 0x0000000141340ED0
};

// A UDP or TCP listener for an address, made for a context that it holds weakly (inferred from its callers).
// 0x0000000141340BB0
Socket_141340BB0::Socket_141340BB0(Address_13463A0 tTo, Weak_141340BB0 tContext)
    : Base_141340BB0(tContext), tOwner((pVtbl = g_00000001417F9700, pVtbl08 = g_00000001417F9680, tContext)), tAddress(tTo), bClosed(false)
{
    pHandle = sub_000000014081D670(&pVtbl08, tQueue.pShared);
    sub_0000000141340ED0(tTo);
}
