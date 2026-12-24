// iblis: std:c++17
#include <new>
#include <atomic>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Sink_1412EF340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Report(unsigned long long nTicket, int nKind, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nTicket);
};
struct Object_00000001412F0E60;
void sub_00000001412F0E60(Object_00000001412F0E60* pObject);   // 0x00000001412F0E60
struct Object_14132F0A0;
void sub_000000014132F0A0(Object_14132F0A0* pObject);   // 0x000000014132F0A0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Counts_1412F5A30
{
    void* pVtbl;                            // 0x00
    std::atomic<int> nUses;                 // 0x08

    bool TryAdd()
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
struct Ref_1412F5A30
{
    void* p;                                // 0x00
    Counts_1412F5A30* pCounts;              // 0x08

    Ref_1412F5A30(const Ref_1412F5A30& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts && !pCounts->TryAdd())
            p = nullptr;
    }
};
struct Address_1412EF340 { unsigned long long a[8]; };
struct Service_1412EF340
{
    char unk0x000[0x10];
    char tClient[0x200];                    // 0x010
    Sink_1412EF340 tSink;                  // 0x210
};
// The captures.
struct Bound_1412F5A30
{
    Service_1412EF340* pService;           // 0x00
    unsigned long long nTicket;             // 0x08
    Address_1412EF340 tAddresses;          // 0x10
    unsigned short nPort;                   // 0x50
    Ref_1412F5A30 tFirst;                   // 0x58
    Ref_1412F5A30 tSecond;                  // 0x68

    Bound_1412F5A30(Service_1412EF340* p, unsigned long long n, const Address_1412EF340& t, unsigned short nP, const Ref_1412F5A30& t1, const Ref_1412F5A30& t2)
        : pService(p), nTicket(n), tAddresses(t), nPort(nP), tFirst(t1), tSecond(t2) {}
    Bound_1412F5A30(const Bound_1412F5A30& t);
    ~Bound_1412F5A30() { sub_00000001412F0E60(reinterpret_cast<Object_00000001412F0E60*>(this)); }
};
struct Impl_1412F5A30
{
    char a[0x80];

    Impl_1412F5A30(const Bound_1412F5A30& t);   // 0x00000001412F5A30
};
struct Handler_1412EF340
{
    virtual void Destroy(int nFlags);
};
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1412F4B00(Bound_1412F5A30 t)
    {
        nTag = 1;
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Impl_1412F5A30), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Impl_1412F5A30(t);
    }
    ~Payload_1412F4B00()
    {
        Handler_1412EF340* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1412EF340*)(nTag & ~1ULL) : (Handler_1412EF340*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Client_141326950
{
    void sub_000000014137FAA0(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014137FAA0
};
extern void* g_000000014170DFC0[];   // 0x000000014170DFC0
struct Text_1412EF340
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_1412EF340() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Empty_1412EF340
{
    const void* pVtbl;                      // 0x00
    Text_1412EF340 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Empty_1412EF340() { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); pVtbl = g_000000014170DFC0; }
    ~Empty_1412EF340() { sub_000000014132F0A0(reinterpret_cast<Object_14132F0A0*>(this)); }
};
struct Closure_1412EF340
{
    Service_1412EF340* pService;           // 0x00
    unsigned long long nTicket;             // 0x08
    Address_1412EF340 tAddresses;          // 0x10
};

// Starts the first kind of nat punch: says so, then asks the server; the answer goes on with the addresses and the port.
// 0x00000001412EF340
void sub_00000001412EF340(Closure_1412EF340* pClosure, unsigned short nPort, const Ref_1412F5A30& tFirst, const Ref_1412F5A30& tSecond)
{
    pClosure->pService->tSink.Report(pClosure->nTicket, 0, "Checking Nat Punch Type 1...", "NatPunch.Commencing");
    Empty_1412EF340 tEmpty;
    reinterpret_cast<Client_141326950*>(pClosure->pService->tClient)->sub_000000014137FAA0(&tEmpty, const_cast<Payload_1412F4B00&>(static_cast<const Payload_1412F4B00&>(
        Payload_1412F4B00(Bound_1412F5A30(pClosure->pService, pClosure->nTicket, pClosure->tAddresses, nPort, tFirst, tSecond)))));
}
