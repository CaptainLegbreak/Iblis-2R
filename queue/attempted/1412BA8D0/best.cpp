// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_000000014162C020[];   // 0x000000014162C020

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    void AddWeak() { nWeaks.fetch_add(1); }
    void ReleaseWeak()
    {
        if (nWeaks-- == 1)
            DeleteThis();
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

struct Socket_1412BA110
{
    char aData[0x130];

    Socket_1412BA110(Address_13463A0 tAddress, Weak_1412BA110 tContext);   // 0x00000001412BA110
};

struct SharedBlock_1412BA8D0
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
    union Storage
    {
        Storage() {}
        ~Storage() {}
        Socket_1412BA110 tObject;
    } uStorage;                             // 0x10

    static void* operator new(unsigned long long nSize) noexcept;
    SharedBlock_1412BA8D0(const Address_13463A0& tAddress, const Weak_1412BA110& tFrom) : nUses(1), nWeaks(1)
    {
        pVtbl = g_000000014162C020;
        new (&uStorage.tObject) Socket_1412BA110(tAddress, tFrom);
    }
};

inline IAllocator* GetAllocator_1412BA8D0()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
inline void* SharedBlock_1412BA8D0::operator new(unsigned long long nSize) noexcept
{
    return GetAllocator_1412BA8D0()->Alloc(nSize, 0x10);
}

struct Shared_1412BA8D0
{
    Socket_1412BA110* pObject;              // 0x00
    SharedBlock_1412BA8D0* pBlock;          // 0x08
};

struct Factory_1412BA8D0
{
    Shared_1412BA8D0* Make(Shared_1412BA8D0* pOut, Address_13463A0 tAddress, Weak_1412BA110 tContext);
};

// make_shared for a socket: one block from the default allocator holds the reference counts and the socket.
// 0x00000001412BA8D0
Shared_1412BA8D0* Factory_1412BA8D0::Make(Shared_1412BA8D0* pOut, Address_13463A0 tAddress, Weak_1412BA110 tContext)
{
    SharedBlock_1412BA8D0* pBlock = new SharedBlock_1412BA8D0(tAddress, tContext);
    pOut->pBlock = pBlock;
    pOut->pObject = &pBlock->uStorage.tObject;
    return pOut;
}
