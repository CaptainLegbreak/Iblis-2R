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

struct Client_1412BD730
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual bool IsServer();                // slot 10
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412BD730
{
    Client_1412BD730* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412BD730(const Weak_1412BD730& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412BD730()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

struct Shared_1412BD730
{
    Client_1412BD730* pObject;                         // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    explicit Shared_1412BD730(const Weak_1412BD730& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1412BD730()
    {
        if (pRep)
            pRep->Release();
    }
};

extern const char g_000000014170C9A8[];   // 0x000000014170C9A8

struct Handle_1412BD4C0;
Handle_1412BD4C0* sub_00000001412BD4C0(Handle_1412BD4C0* pThis);   // 0x00000001412BD4C0
struct Handle_1412BD4C0
{
    void* pShared;

    __forceinline Handle_1412BD4C0() { sub_00000001412BD4C0(this); }
};
struct Queue_1412BF980
{
    char a[0xA0];

    Queue_1412BF980();   // 0x00000001412BF980
};
struct Queue_1412BFDD0
{
    char a[0xA0];

    Queue_1412BFDD0();   // 0x00000001412BFDD0
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* p);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* p);
struct Lock1_1412BD730
{
    void* p;
    Lock1_1412BD730() { InitializeSRWLock(this); }
};
struct Lock2_1412BD730
{
    char a[0x28];
    Lock2_1412BD730() { InitializeCriticalSection(this); }
};
struct SharedBlock_1401405C0;
struct SharedInt_1401405C0
{
    int* pValue;                            // 0x00
    SharedBlock_1401405C0* pBlock;          // 0x08

    SharedInt_1401405C0(const SharedInt_1401405C0& t);
    ~SharedInt_1401405C0();
};
SharedInt_1401405C0 sub_00000001401405C0();   // 0x00000001401405C0

struct Object_1407AC4D0;
Object_1407AC4D0* sub_00000001407AC4D0(void* pFirst, void* pSecond);   // 0x00000001407AC4D0

struct Connection_1412BD730
{
    const void* pVtbl;                      // 0x000
    Object_1407AC4D0* pHandle;              // 0x008
    Handle_1412BD4C0 tShared;               // 0x010
    void* pLoop;                            // 0x018
    Weak_1412BD730 tClient;                 // 0x020
    Queue_1412BF980 tQueue30;               // 0x030
    Queue_1412BF980 tQueueD0;               // 0x0D0
    Queue_1412BF980 tQueue170;              // 0x170
    Queue_1412BFDD0 tQueue210;              // 0x210
    bool bServer;                           // 0x2B0
    bool bClosed;                           // 0x2B1
    Lock1_1412BD730 tLock2B8;               // 0x2B8
    Lock2_1412BD730 tLock2C0;               // 0x2C0
    SharedInt_1401405C0 tCount;             // 0x2E8

    Connection_1412BD730(void* pLoop, Weak_1412BD730 tClient);
};

// A TCP connection, made for a client that it holds weakly.
// 0x00000001412BD730
Connection_1412BD730::Connection_1412BD730(void* pTheLoop, Weak_1412BD730 tTheClient)
    : pVtbl(g_000000014170C9A8), pHandle(nullptr), pLoop(pTheLoop), tClient(tTheClient), bClosed(false), tCount(sub_00000001401405C0())
{
    pHandle = sub_00000001407AC4D0(this, tShared.pShared);
    Shared_1412BD730 t(tClient);
    bServer = t.pObject && t.pObject->IsServer();
}
