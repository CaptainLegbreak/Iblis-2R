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

struct Listener_1412C0B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void OnError(const String_1400357E0& tText);   // slot 9
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412C0B70
{
    Listener_1412C0B70* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412C0B70() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412C0B70(const Weak_1412C0B70& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412C0B70()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Shared_1412C0B70
{
    Listener_1412C0B70* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Shared_1412C0B70(const Weak_1412C0B70& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1412C0B70()
    {
        if (pRep)
            pRep->Release();
    }
};
// A counted pointer that doesn't keep its object alive.
struct WeakOwner_1412C0B70
{
    void* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    WeakOwner_1412C0B70() : pObject(nullptr), pRep(nullptr) {}
    WeakOwner_1412C0B70(const WeakOwner_1412C0B70& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~WeakOwner_1412C0B70()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct SharedOwner_1412C0B70
{
    void* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    SharedOwner_1412C0B70(const WeakOwner_1412C0B70& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~SharedOwner_1412C0B70()
    {
        if (pRep)
            pRep->Release();
    }
};
void sub_00000001412BD990(void* pThis);   // 0x00000001412BD990
// iblis: differs only the queue is passed here; the call sets no other register
struct Stream_1412C0B70
{
    char unk0x00[0xA8];
    unsigned long long nPendingBytes;       // 0xA8
    unsigned long long nPendingWrites;      // 0xB0
    char unk0xB8[8];
    char tQueue[0x20];                      // 0xC0
    Weak_1412C0B70 tListener;              // 0xE0
};
struct Closure_1412C0B70
{
    WeakOwner_1412C0B70 tOwner;            // 0x00
    Stream_1412C0B70* pStream;             // 0x10
    unsigned long long nBytes;              // 0x18
};

// A write is done: takes its bytes off what waits, and tells the listener when it failed.
// 0x00000001412C0B70
void sub_00000001412C0B70(Closure_1412C0B70* pClosure, int nStatus)
{
    SharedOwner_1412C0B70 tOwner(pClosure->tOwner);
    if (tOwner.pObject)
    {
        pClosure->pStream->nPendingBytes -= pClosure->nBytes;
        --pClosure->pStream->nPendingWrites;
        Stream_1412C0B70* pStream = pClosure->pStream;
        Shared_1412C0B70 tListener(pStream->tListener);
        if (!tListener.pObject)
        {
            sub_00000001412BD990(pStream->tQueue);
            return;
        }
        if (nStatus < 0)
            tListener.pObject->OnError(String_1400357E0("bsNetwork write Error", 21));
    }
}
