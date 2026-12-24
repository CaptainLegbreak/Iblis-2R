// iblis: std:c++17
#include <atomic>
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

    __forceinline bool Lock()
    {
        std::atomic<long>& a = *reinterpret_cast<std::atomic<long>*>(const_cast<long*>(&nUses));
        long n;
        do
        {
            n = a.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!a.compare_exchange_strong(n, n + 1));
        return true;
    }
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

#include <string.h>
struct Address_1412C1F30
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34
};
struct Listener_1412C1F30
{
    virtual void Slot0();
    virtual void OnBound(unsigned short nPort);
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnError(const String_1400357E0& tText);
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412C1F30
{
    Listener_1412C1F30* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412C1F30() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412C1F30(const Weak_1412C1F30& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412C1F30()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Shared_1412C1F30
{
    Listener_1412C1F30* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Shared_1412C1F30(const Weak_1412C1F30& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1412C1F30()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Host_1412BF8B0
{
    unsigned int GetAddress();   // 0x00000001412BF8B0
};
// An address: IPv4 (1), IPv6 (2) or a host name on the heap (3).
struct Address_1412BF8B0
{
    union
    {
        unsigned int nIPv4;
        char* pName;
        unsigned long long aWords[2];
    };
    int nKind;                              // 0x10

    Address_1412BF8B0() { memset(this, 0, sizeof(*this)); }
    ~Address_1412BF8B0()
    {
        if (nKind == 3)
        {
            char* p = pName;
            if (p)
                sub_0000000140B3AC60()->Free(p);
        }
    }
    void Normalize();   // 0x00000001407AB500
};
struct Options_1407AEBF0
{
    bool b0;
    bool b1;

    Options_1407AEBF0() : b0(false), b1(false) {}
};
bool sub_00000001407AEBF0(void* pLoop, unsigned short nPort, Options_1407AEBF0 tOptions, Address_1412BF8B0* pAddress);   // 0x00000001407AEBF0
struct Server_1412C1F30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Address_1412C1F30 GetLocalAddress();

    char unk0x08[0x18];
    Weak_1412C1F30 tListener;              // 0x20
    int nKind;                              // 0x30
    char unk0x34[0x30];
    unsigned short nPort;                   // 0x64
    char unk0x66[0xA];
    void* pLoop;                            // 0x70

    void Bind();
};

// Binds the server's socket to its host and port, and tells the listener how it went.
// 0x00000001412C1F30
void Server_1412C1F30::Bind()
{
    Shared_1412C1F30 tShared(tListener);
    if (tShared.pObject && nKind == 2)
    {
        const unsigned int nAddress = reinterpret_cast<Host_1412BF8B0*>(&nKind)->GetAddress();
        Address_1412BF8B0 tAddress;
        if (nAddress)
        {
            tAddress.nKind = 1;
            tAddress.nIPv4 = nAddress;
        }
        tAddress.Normalize();
        if (sub_00000001407AEBF0(pLoop, nPort, Options_1407AEBF0(), &tAddress))
            tShared.pObject->OnBound(GetLocalAddress().nPort);
        else
            tShared.pObject->OnError(String_1400357E0("Unable to bind TCP Host", 23));
    }
}
