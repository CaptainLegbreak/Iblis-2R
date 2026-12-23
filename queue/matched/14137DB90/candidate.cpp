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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Sink_14137DB90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Report(unsigned long long nTicket, int nKind, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nTicket);
};
struct Object_000000014137F6B0;
void sub_000000014137F6B0(Object_000000014137F6B0* pObject);   // 0x000000014137F6B0
struct Object_1413BD430;
void sub_00000001413BD430(Object_1413BD430* pObject);   // 0x00000001413BD430
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Counts_141384220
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
struct Ref_141384220
{
    void* p;                                // 0x00
    Counts_141384220* pCounts;              // 0x08

    Ref_141384220(const Ref_141384220& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts && !pCounts->TryAdd())
            p = nullptr;
    }
};
struct Address_14137DB90 { unsigned long long a[8]; };
struct Service_14137DB90
{
    char unk0x000[0x10];
    char tClient[0x200];                    // 0x010
    Sink_14137DB90 tSink;                  // 0x210
};
// The captures.
struct Bound_141384220
{
    Service_14137DB90* pService;           // 0x00
    unsigned long long nTicket;             // 0x08
    Address_14137DB90 tAddresses;          // 0x10
    unsigned short nPort;                   // 0x50
    Ref_141384220 tFirst;                   // 0x58
    Ref_141384220 tSecond;                  // 0x68

    Bound_141384220(Service_14137DB90* p, unsigned long long n, const Address_14137DB90& t, unsigned short nP, const Ref_141384220& t1, const Ref_141384220& t2)
        : pService(p), nTicket(n), tAddresses(t), nPort(nP), tFirst(t1), tSecond(t2) {}
    Bound_141384220(const Bound_141384220& t);
    ~Bound_141384220() { sub_000000014137F6B0(reinterpret_cast<Object_000000014137F6B0*>(this)); }
};
struct Impl_141384220
{
    char a[0x80];

    Impl_141384220(const Bound_141384220& t);   // 0x0000000141384220
};
struct Handler_14137DB90
{
    virtual void Destroy(int nFlags);
};
struct Payload_1413832F0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1413832F0(Bound_141384220 t)
    {
        nTag = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Impl_141384220), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Impl_141384220(t);
    }
    ~Payload_1413832F0()
    {
        Handler_14137DB90* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14137DB90*)(nTag & ~1ULL) : (Handler_14137DB90*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Client_1413B4CD0
{
    void sub_000000014140E8C0(void* pTarget, Payload_1413832F0& tHandler);   // 0x000000014140E8C0
};
extern void* g_00000001417FB418[];   // 0x00000001417FB418
struct Text_14137DB90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14137DB90() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Empty_14137DB90
{
    const void* pVtbl;                      // 0x00
    Text_14137DB90 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Empty_14137DB90() { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); pVtbl = g_00000001417FB418; }
    ~Empty_14137DB90() { sub_00000001413BD430(reinterpret_cast<Object_1413BD430*>(this)); }
};
struct Closure_14137DB90
{
    Service_14137DB90* pService;           // 0x00
    unsigned long long nTicket;             // 0x08
    Address_14137DB90 tAddresses;          // 0x10
};

// Starts the first kind of nat punch: says so, then asks the server; the answer goes on with the addresses and the port.
// 0x000000014137DB90
void sub_000000014137DB90(Closure_14137DB90* pClosure, unsigned short nPort, const Ref_141384220& tFirst, const Ref_141384220& tSecond)
{
    pClosure->pService->tSink.Report(pClosure->nTicket, 0, "Checking Nat Punch Type 1...", "NatPunch.Commencing");
    Empty_14137DB90 tEmpty;
    reinterpret_cast<Client_1413B4CD0*>(pClosure->pService->tClient)->sub_000000014140E8C0(&tEmpty, const_cast<Payload_1413832F0&>(static_cast<const Payload_1413832F0&>(
        Payload_1413832F0(Bound_141384220(pClosure->pService, pClosure->nTicket, pClosure->tAddresses, nPort, tFirst, tSecond)))));
}
