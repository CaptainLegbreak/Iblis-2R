// iblis: std:c++17
#include <atomic>
#include <new>
#include <cstring>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    // Takes a use, unless there is none left.
    __forceinline bool TryUse()
    {
        long n;
        do
        {
            n = nUses.load();
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_strong(n, n + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline Shared(T* p, Counts* c) : pObject(p), pCounts(c) {}
    __forceinline ~Shared()
    {
        if (pCounts)
            pCounts->Release();
    }
};
template <class T> struct Weak
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Shared<T> Lock() const
    {
        Counts* const p = pCounts;
        if (p && p->TryUse())
            return Shared<T>(pObject, p);
        return Shared<T>();
    }
};
struct Host_1413465A0
{
    int nState;                             // 0x00
    char a04[0x30];
    unsigned short nPort;                   // 0x34

    unsigned int GetAddress();   // 0x00000001413465A0
};
struct Value_14081C560
{
    union
    {
        unsigned int nAddress4;
        void* pMemory;
        unsigned long long a[2];
    };                                      // 0x00
    int nKind;                              // 0x10

    __forceinline Value_14081C560(unsigned int n)
    {
        memset(this, 0, sizeof(*this));
        if (n != 0)
        {
            nKind = 1;
            nAddress4 = n;
        }
    }
    __forceinline ~Value_14081C560()
    {
        if (nKind == 3)
        {
            void* const p = pMemory;
            if (p)
                sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void Normalize(Value_14081C560* p);   // 0x000000014081C620
struct Flags
{
    unsigned char a, b;

    __forceinline Flags(unsigned char a_, unsigned char b_) : a(a_), b(b_) {}
};
bool sub_000000014081FD10(void* pNetwork, unsigned short nPort, Flags tFlags, const Value_14081C560* pAddress);   // 0x000000014081FD10
struct Address
{
    int nKind;                              // 0x00
    Text_1413A0190 tHost;                   // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct IServerEvents
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void OnBound(unsigned short nPort);
    virtual void OnError(const Text_1413A0190& tWhat);
};
struct UdpServer
{
    virtual void Slot0(); virtual void Slot1();
    virtual Address GetAddress() const;
    char a08[8];                            // 0x08
    void* pNetwork;                         // 0x10
    char a18[0x10];
    Weak<IServerEvents> tEvents;            // 0x28
    Host_1413465A0 tHost;                   // 0x38

    void Bind(Address tFrom);
};

// Binds the server to its address and port and tells its owner how it went.
// 0x0000000141340ED0
void UdpServer::Bind(Address tFrom)
{
    const Shared<IServerEvents> tKeep = tEvents.Lock();
    if (!tKeep.pObject)
        return;
    Value_14081C560 tAddress(tHost.GetAddress());
    Normalize(&tAddress);
    if (sub_000000014081FD10(pNetwork, tHost.nPort, Flags(0, 1), &tAddress))
    {
        const Address tBound = GetAddress();
        tKeep.pObject->OnBound(tBound.nPort);
    }
    else
        tKeep.pObject->OnError(Text_1413A0190("Unablet o bind port for UDP server", 34));
}
