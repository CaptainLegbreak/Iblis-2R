// iblis: std:c++17
#include <atomic>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// Text with its own storage; the top bit of the capacity says that it is not owned.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Counts
{
    void* pVtbl;                            // 0x00
    std::atomic<int> nUses;                 // 0x08

    __forceinline bool TryAdd()
    {
        int n = nUses.load(std::memory_order_relaxed);
        while (n != 0)
        {
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        }
        return false;
    }
};
// A pointer with its shared counts: a copy takes a use, and is empty when the object has already gone.
struct Ref
{
    void* p;                                // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Ref(const Ref& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts)
            if (!pCounts->TryAdd())
                p = nullptr;
    }
};
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct Object_00000001412F0E60;
void sub_00000001412F0E60(Object_00000001412F0E60* pObject);   // 0x00000001412F0E60
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target
{
    virtual void Destroy(int nFlags);
};
struct Handler;
struct ITimers
{
    virtual unsigned long long Start(const String_1400357E0& tName, int nMilliseconds, Handler&& tHandler);
};
struct IPorts
{
    virtual void Slot0();
    virtual void Forward(unsigned short nPort, Handler&& tHandler);
};
struct GameMaster
{
    char a000[0x28];
    ITimers* pTimers;                       // 0x028
    char a030[0x40 - 0x30];
    IPorts* pPorts;                         // 0x040
    char a048[0x210 - 0x48];
    IProgress tProgress;                    // 0x210
};
// The steps that follow, each with the client and the test's number; copied whole.

struct Step { union { struct { GameMaster* pMaster; unsigned long long nId; }; unsigned long long a[2]; }; };
struct Steps4 { Step t0, t1, t2, t3; __forceinline Steps4(const Steps4& o) : t0(o.t0), t1(o.t1), t2(o.t2), t3(o.t3) {} };
struct Steps5 { Step t0, t1, t2, t3, t4; __forceinline Steps5(const Steps5& o) : t0(o.t0), t1(o.t1), t2(o.t2), t3(o.t3), t4(o.t4) {} };
struct UpnpTest;
struct OnTimeout
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    Steps4 tSteps;                          // 0x10
    unsigned short nPort;                   // 0x50
    Ref tFirst;                             // 0x58
    Ref tSecond;                            // 0x68

    __forceinline OnTimeout(GameMaster* p, unsigned long long n, const Steps4& t, unsigned short nThePort, const Ref& a, const Ref& b) : pMaster(p), nId(n), tSteps(t), nPort(nThePort), tFirst(a), tSecond(b) {}
    __forceinline ~OnTimeout() { sub_00000001412F0E60((Object_00000001412F0E60*)this); }
};
struct OnForwarded
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nTimer;              // 0x08
    unsigned long long nId;                 // 0x10
    Steps4 tSteps;                          // 0x18
    Ref tFirst;                             // 0x58
    Ref tSecond;                            // 0x68
    Steps5 tNext;                           // 0x78
    unsigned short nPort;                   // 0xC8

    __forceinline OnForwarded(GameMaster* p, unsigned long long nTheTimer, unsigned long long n, const Steps4& t, const Ref& a, const Ref& b, const Steps5& t5, unsigned short nThePort) : pMaster(p), nTimer(nTheTimer), nId(n), tSteps(t), tFirst(a), tSecond(b), tNext(t5), nPort(nThePort) {}
    __forceinline ~OnForwarded() { sub_00000001412F0E60((Object_00000001412F0E60*)this); }
};
struct Bound_1412F5AF0;
struct Impl_1412F5AF0
{
    Impl_1412F5AF0(const Bound_1412F5AF0& t);   // 0x00000001412F5AF0
    char a00[0x80];
};
struct Bound_1412F5BB0;
struct Impl_1412F5BB0
{
    Impl_1412F5BB0(const Bound_1412F5BB0& t);   // 0x00000001412F5BB0
    char a00[0xD8];
};
// A callable slot: inline, its vtable first, or on the heap behind a pointer whose lowest bit is set; 1 alone is empty.
struct Handler
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08

    template <class T> __forceinline void* Allocate()
    {
        nValue = 1;
        void* const p = sub_0000000140B3AC60()->Allocate(sizeof(T), 0x10);
        if (p != this)
            nValue = reinterpret_cast<unsigned long long>(p) | 1;
        return p;
    }
    __forceinline Handler(OnTimeout t) { ::new (Allocate<Impl_1412F5AF0>()) Impl_1412F5AF0(reinterpret_cast<const Bound_1412F5AF0&>(t)); }
    __forceinline Handler(OnForwarded t) { ::new (Allocate<Impl_1412F5BB0>()) Impl_1412F5BB0(reinterpret_cast<const Bound_1412F5BB0&>(t)); }
    __forceinline ~Handler()
    {
        Target* const p = bHeap ? reinterpret_cast<Target*>(nValue & ~1ull) : reinterpret_cast<Target*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct UpnpTest
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    Steps4 tSteps;                          // 0x10
    Steps5 tNext;                           // 0x50

    void sub_00000001412F01D0(unsigned short nPort, const Ref& tFirst, const Ref& tSecond) const;
};


// Asks the router to forward the port, and goes on when it answers or after five seconds.
// 0x00000001412F01D0
void UpnpTest::sub_00000001412F01D0(unsigned short nPort, const Ref& tFirst, const Ref& tSecond) const
{
    pMaster->tProgress.Report(nId, 0, "Checking UPNP port forward...", "Upnp.Commencing");
    ITimers* const pTimers = pMaster->pTimers;
    const unsigned long long nTimer = pTimers->Start(String_1400357E0("", 0), 5000, Handler(OnTimeout(pMaster, nId, tSteps, nPort, tFirst, tSecond)));
    IPorts* const pPorts = pMaster->pPorts;
    pPorts->Forward(nPort, Handler(OnForwarded(pMaster, nTimer, nId, tSteps, tFirst, tSecond, tNext, nPort)));
}
