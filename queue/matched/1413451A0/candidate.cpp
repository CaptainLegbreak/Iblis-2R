// iblis: std:c++17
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
struct Weak_1413451A0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_1413451A0(const Weak_1413451A0& t)
    {
        void* pO = t.pObject;
        RefCount_0000000140847080* p = t.pRep;
        if (p)
            p->AddWeak();
        pObject = pO;
        pRep = p;
    }
    ~Weak_1413451A0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Connection_1413451A0;
struct Weak_1413451A0;
struct Target_1413451A0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1413451A0
{
    unsigned long long aWords[5];           // 0x00

    Callback_1413451A0() {}
    Callback_1413451A0(Connection_1413451A0* p, const Weak_1413451A0& t);
    ~Callback_1413451A0()
    {
        Target_1413451A0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413451A0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413451A0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern void* g_00000001417F9DF8[];   // 0x00000001417F9DF8

struct Connection_1413451A0;
// What to call: the connection, held weakly.
struct Bound_1413451A0
{
    Connection_1413451A0* pConnection;      // 0x00
    Weak_1413451A0 tAlive;                  // 0x08

    Bound_1413451A0(Connection_1413451A0* p, const Weak_1413451A0& t) : tAlive(t) { pConnection = p; }
};
struct Loop_1413451A0
{
    virtual void Slot0();
    virtual unsigned long long Post(const String_140035890& tName, const Callback_1413451A0& tCallback);
};
struct Queue_1413467B0
{
    char a[0xA0];

    void Push(const unsigned long long& tValue);   // 0x00000001413467B0
};
struct Connection_1413451A0
{
    char unk0x000[0x18];
    Loop_1413451A0* pLoop;                  // 0x018
    char unk0x020[0xB0];
    Queue_1413467B0 tPosted;                // 0x0D0
    char unk0x170[0x178];
    Weak_1413451A0 tAlive;                  // 0x2E8
};
inline Callback_1413451A0::Callback_1413451A0(Connection_1413451A0* p, const Weak_1413451A0& t)
{
    Bound_1413451A0* pBound = reinterpret_cast<Bound_1413451A0*>(aWords + 1);
    void* pObject = t.pObject;
    RefCount_0000000140847080* pRep = t.pRep;
    if (pRep)
        pRep->AddWeak();
    pBound->pConnection = p;
    pBound->tAlive.pObject = pObject;
    pBound->tAlive.pRep = pRep;
    aWords[0] = (unsigned long long)g_00000001417F9DF8;
}
// The socket went away: tells the loop, under the name of the original's method, and keeps the number that the loop gives.
// 0x00000001413451A0
void sub_00000001413451A0(Connection_1413451A0* pConnection)
{
    Weak_1413451A0 tAlive(pConnection->tAlive);
    const unsigned long long nId = pConnection->pLoop->Post(String_140035890("TcpClientImpl::bsSocketDisconnected", 0x23), Callback_1413451A0(pConnection, tAlive));
    pConnection->tPosted.Push(nId);
}
