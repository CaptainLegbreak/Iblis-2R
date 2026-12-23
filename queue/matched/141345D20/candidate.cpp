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

struct Shared_1413471B0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Shared_1413471B0() : pObject(nullptr), pRep(nullptr) {}
};
Shared_1413471B0 sub_00000001413471B0(void* pLoop, void* p10, Address_13463A0 tAddress, Address_13463A0 tFrom, Weak_141340BB0 tContext);   // 0x00000001413471B0

struct Factory_141345D20
{
    void* p00;                              // 0x00
    void* pLoop;                            // 0x08
    void* p10;                              // 0x10

    Shared_1413471B0 sub_0000000141345D20(Address_13463A0 tAddress, Weak_141340BB0 tContext, const Address_13463A0& tFrom);
};

// Makes a connection from one address to another; none for an address of kind 4.
// 0x0000000141345D20
Shared_1413471B0 Factory_141345D20::sub_0000000141345D20(Address_13463A0 tAddress, Weak_141340BB0 tContext, const Address_13463A0& tFrom)
{
    if (tAddress.nKind == 4)
        return Shared_1413471B0();
    return sub_00000001413471B0(pLoop, p10, tAddress, tFrom, tContext);
}
