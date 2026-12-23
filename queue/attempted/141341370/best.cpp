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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern const char g_00000001417187A8[];   // 0x00000001417187A8

class RefCount_0000000140847080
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

struct Socket_141340BB0
{
    char aData[0x130];

    Socket_141340BB0(Address_13463A0 tAddress, Weak_141340BB0 tContext);   // 0x0000000141340BB0
};

struct SharedBlock_141341370
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
    union Storage
    {
        Storage() {}
        ~Storage() {}
        Socket_141340BB0 tObject;
    } uStorage;                             // 0x10

    static void* operator new(unsigned long long nSize) noexcept;
    SharedBlock_141341370(const Address_13463A0& tAddress, const Weak_141340BB0& tFrom) : nUses(1), nWeaks(1)
    {
        pVtbl = g_00000001417187A8;
        new (&uStorage.tObject) Socket_141340BB0(tAddress, tFrom);
    }
};

inline IAllocator* GetAllocator_141341370()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
inline void* SharedBlock_141341370::operator new(unsigned long long nSize) noexcept
{
    return GetAllocator_141341370()->Alloc(nSize, 0x10);
}

struct Shared_141341370
{
    Socket_141340BB0* pObject;              // 0x00
    SharedBlock_141341370* pBlock;          // 0x08
};

struct Factory_141341370
{
    Shared_141341370* Make(Shared_141341370* pOut, Address_13463A0 tAddress, Weak_141340BB0 tContext);
};

// make_shared for a socket: one block from the default allocator holds the reference counts and the socket.
// 0x0000000141341370
Shared_141341370* Factory_141341370::Make(Shared_141341370* pOut, Address_13463A0 tAddress, Weak_141340BB0 tContext)
{
    SharedBlock_141341370* pBlock = new SharedBlock_141341370(tAddress, tContext);
    pOut->pBlock = pBlock;
    pOut->pObject = &pBlock->uStorage.tObject;
    return pOut;
}
