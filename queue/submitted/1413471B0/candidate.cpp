// iblis: std:c++17
#include <atomic>
#include <new>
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

    bool Lock()
    {
        std::atomic<long>& a = *reinterpret_cast<std::atomic<long>*>(const_cast<long*>(&nUses));
        long n = a.load(std::memory_order_relaxed);
        if (n == 0)
            return false;
        do
        {
            if (a.compare_exchange_strong(n, n + 1))
                return true;
        } while (n != 0);
        return false;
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
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Client_1413471B0;
struct Counts_1413471B0
{
    RefCount_0000000140847080* p;           // 0x00
};
// Knows the counted pointer that holds it.
struct Self_1413471B0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    void Set(void* p, RefCount_0000000140847080* pNew)
    {
        if (pNew)
            pNew->AddWeak();
        Counts_1413471B0 tOld;
        tOld.p = pRep;
        pObject = p;
        pRep = pNew;
        if (tOld.p)
            tOld.p->ReleaseWeak();
    }
};
struct Base_1413471B0
{
    virtual void Slot0();
};
struct Client_1413471B0 : Base_1413471B0, Self_1413471B0
{
    char a18[0x3A8];                        // 0x18
};
struct Block_14134A9F0
{
    char a00[0x10];                         // 0x00
    char aClient[0x3C0];                    // 0x10

    Block_14134A9F0(void* pLoop, void* p20, const Address_14134A9F0& tHost, const Address_14134A9F0& tLocal, const Weak_1413441D0& tListener);   // 0x000000014134A9F0
};
struct Shared_1413471B0
{
    Client_1413471B0* pObject;                           // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Shared_1413471B0(Client_1413471B0* p, RefCount_0000000140847080* pR) : pObject(p), pRep(pR) {
        if (Self_1413471B0* pSelf = p)
            pSelf->Set(p, pR);
    }
    Shared_1413471B0(const Shared_1413471B0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->Lock())
            pObject = nullptr;
    }
    Shared_1413471B0(Shared_1413471B0&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~Shared_1413471B0()
    {
        if (pRep)
            pRep->Release();
    }
};
// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct Target_1413471B0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Target_1413471B0* Get() { return bHeap ? reinterpret_cast<Target_1413471B0*>(nValue & ~1ull) : reinterpret_cast<Target_1413471B0*>(this); }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const void* g_00000001417F9FA8[];   // 0x00000001417F9FA8
// iblis: differs the others declare it as void*[], this function needs the members
struct Impl_1413471B0
{
    const void* pVtbl;                      // 0x00
    Shared_1413471B0 tObject;                       // 0x08

    Impl_1413471B0(Shared_1413471B0&& t) : tObject(static_cast<Shared_1413471B0&&>(t)) { pVtbl = g_00000001417F9FA8; }
};
struct Callback_1413471B0
{
    unsigned long long aWords[5];           // 0x00

    Callback_1413471B0(const Shared_1413471B0& t) { ::new (aWords) Impl_1413471B0(Shared_1413471B0(t)); }
    ~Callback_1413471B0()
    {
        if (Target_1413471B0* p = reinterpret_cast<Tagged14005F1C0*>(aWords)->Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Loop_1413471B0
{
    virtual void Slot0();
    virtual void Post(const String_140035890& tName, const Callback_1413471B0& tWork);
};
inline Shared_1413471B0 MakeClient_1413471B0(Loop_1413471B0* pLoop, void* p20, const Address_14134A9F0& tHost, const Address_14134A9F0& tLocal, const Weak_1413441D0& tListener)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_14134A9F0), 16);
    Block_14134A9F0* pBlock = !pMemory ? nullptr : ::new (pMemory) Block_14134A9F0(pLoop, p20, tHost, tLocal, tListener);
    return Shared_1413471B0(reinterpret_cast<Client_1413471B0*>(pBlock->aClient), reinterpret_cast<RefCount_0000000140847080*>(pBlock));
}

// What the caller gets: the same two pointers under the interface's name.
struct Result_1413471B0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Result_1413471B0(Shared_1413471B0&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~Result_1413471B0();
};
// Makes a connection to a host, and has the network thread connect it.
// 0x00000001413471B0
Result_1413471B0 sub_00000001413471B0(Loop_1413471B0* pLoop, void* p20, Address_14134A9F0 tHost, Address_14134A9F0 tLocal, Weak_1413441D0 tListener)
{
    Shared_1413471B0 tClient = MakeClient_1413471B0(pLoop, p20, tHost, tLocal, tListener);
    pLoop->Post(String_140035890("CreateConnection::Connect", 25), Callback_1413471B0(tClient));
    return static_cast<Shared_1413471B0&&>(tClient);
}
