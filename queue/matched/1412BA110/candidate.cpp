struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

// A network address: its kind (2: a host's text and port), the text, the IPv4 address and the port.
struct Address_13463A0
{
    unsigned int nKind;                     // 0x00
    String_1400357E0 tName;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34
};

// A counted pointer that doesn't keep its object alive.
struct Weak_1412BA110
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412BA110(const Weak_1412BA110& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412BA110()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

extern const char g_000000014170C078[];   // 0x000000014170C078
extern const char g_000000014170C0A0[];   // 0x000000014170C0A0
extern const char g_000000014170C138[];   // 0x000000014170C138

struct Object_1407AC550;
Object_1407AC550* sub_00000001407AC550(void* pArg0, void* pArg1);   // 0x00000001407AC550

class Owner_1412B9930
{
public:
    Owner_1412B9930();   // 0x00000001412B9930

    char unk0x00[0xA0];
    void* pShared;                          // 0xA0
    char unk0xA8[8];
};

struct Raw_1412BA110
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08
};
struct Holder_1412BA110
{
    Raw_1412BA110 t;                       // 0x00

    Holder_1412BA110(const Weak_1412BA110& tFrom)
    {
        Weak_1412BA110 tCopy(tFrom);
        t.pObject = tCopy.pObject;
        t.pRep = tCopy.pRep;
        if (t.pRep)
            t.pRep->AddWeak();
    }
};
struct Base_1412BA110
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl08;                    // 0x08
    Object_1407AC550* pHandle;              // 0x10
    Holder_1412BA110 tContext;              // 0x18

    Base_1412BA110(const Weak_1412BA110& t) : pVtbl(g_000000014170C078), tContext(t) {}
};

struct Socket_1412BA110 : Base_1412BA110
{
    Weak_1412BA110 tOwner;                  // 0x28
    Address_13463A0 tAddress;               // 0x38
    Owner_1412B9930 tQueue;                 // 0x70
    bool bClosed;                           // 0x120

    Socket_1412BA110(Address_13463A0 tAddress, Weak_1412BA110 tContext);
    void sub_00000001412BA430(Address_13463A0 tAddress);   // 0x00000001412BA430
};

// A UDP or TCP listener for an address, made for a context that it holds weakly (inferred from its callers).
// 0x00000001412BA110
Socket_1412BA110::Socket_1412BA110(Address_13463A0 tTo, Weak_1412BA110 tContext)
    : Base_1412BA110(tContext), tOwner((pVtbl = g_000000014170C0A0, pVtbl08 = g_000000014170C138, tContext)), tAddress(tTo), bClosed(false)
{
    pHandle = sub_00000001407AC550(&pVtbl08, tQueue.pShared);
    sub_00000001412BA430(tTo);
}
