#include <atomic>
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

struct Client_1413441D0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual bool IsServer();                // slot 10
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1413441D0
{
    Client_1413441D0* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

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

struct Shared_1413441D0
{
    Client_1413441D0* pObject;                         // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    explicit Shared_1413441D0(const Weak_1413441D0& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1413441D0()
    {
        if (pRep)
            pRep->Release();
    }
};

extern const char g_00000001417F9D50[];   // 0x00000001417F9D50

struct Handle_141343F60;
Handle_141343F60* sub_0000000141343F60(Handle_141343F60* pThis);   // 0x0000000141343F60
struct Handle_141343F60
{
    void* pShared;

    __forceinline Handle_141343F60() { sub_0000000141343F60(this); }
};
struct Queue_141346670
{
    char a[0xA0];

    Queue_141346670();   // 0x0000000141346670
};
struct Queue_141346AC0
{
    char a[0xA0];

    Queue_141346AC0();   // 0x0000000141346AC0
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* p);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* p);
struct Lock1_1413441D0
{
    void* p;
    Lock1_1413441D0() { InitializeSRWLock(this); }
};
struct Lock2_1413441D0
{
    char a[0x28];
    Lock2_1413441D0() { InitializeCriticalSection(this); }
};
struct SharedBlock_14016E820;
struct SharedInt_14016E820
{
    int* pValue;                            // 0x00
    SharedBlock_14016E820* pBlock;          // 0x08

    SharedInt_14016E820(const SharedInt_14016E820& t);
    ~SharedInt_14016E820();
};
SharedInt_14016E820 sub_000000014016E820();   // 0x000000014016E820

struct Object_14081D5F0;
Object_14081D5F0* sub_000000014081D5F0(void* pFirst, void* pSecond);   // 0x000000014081D5F0

struct Connection_1413441D0
{
    const void* pVtbl;                      // 0x000
    Object_14081D5F0* pHandle;              // 0x008
    Handle_141343F60 tShared;               // 0x010
    void* pLoop;                            // 0x018
    Weak_1413441D0 tClient;                 // 0x020
    Queue_141346670 tQueue30;               // 0x030
    Queue_141346670 tQueueD0;               // 0x0D0
    Queue_141346670 tQueue170;              // 0x170
    Queue_141346AC0 tQueue210;              // 0x210
    bool bServer;                           // 0x2B0
    bool bClosed;                           // 0x2B1
    Lock1_1413441D0 tLock2B8;               // 0x2B8
    Lock2_1413441D0 tLock2C0;               // 0x2C0
    SharedInt_14016E820 tCount;             // 0x2E8

    Connection_1413441D0(void* pLoop, Weak_1413441D0 tClient);
};

// A TCP connection, made for a client that it holds weakly.
// 0x00000001413441D0
Connection_1413441D0::Connection_1413441D0(void* pTheLoop, Weak_1413441D0 tTheClient)
    : pVtbl(g_00000001417F9D50), pHandle(nullptr), pLoop(pTheLoop), tClient(tTheClient), bClosed(false), tCount(sub_000000014016E820())
{
    pHandle = sub_000000014081D5F0(this, tShared.pShared);
    Shared_1413441D0 t(tClient);
    bServer = t.pObject && t.pObject->IsServer();
}
