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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412B14E0
{
    virtual void Destroy(int nFlags);
    virtual void Call(const bool& bWhat, const void* pWhat);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412B14E0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412B14E0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412B14E0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412B14E0*>(const_cast<Callback_1412B14E0*>(this));
    }
    void Reset()
    {
        if (Target_1412B14E0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1412B14E0() { Reset(); }
};
void sub_0000000140AFC370(void* pObject, int nValue, ...);   // 0x0000000140AFC370
struct Response_1412B14E0
{
    char unk0x00[8];
    unsigned long long nSize;               // 0x08
};
struct Request_1412B14E0
{
    char unk0x000[0x1E0];
    unsigned long long nLimit;              // 0x1E0
    void* pCurl;                            // 0x1E8
    char unk0x1F0[0x208 - 0x1F0];
    Response_1412B14E0 tResponse;          // 0x208
    char unk0x218[0x250 - 0x218];
    int nStatus;                            // 0x250
    int nError;                             // 0x254
    Callback_1412B14E0 tDone;              // 0x258

    __forceinline void Finish(unsigned int nResult)
    {
        int nHttp = 0;
        sub_0000000140AFC370(pCurl, 0x200002, &nHttp);
        int n;
        if (nResult == 0 && nLimit && tResponse.nSize < nLimit)
            n = 8;
        else
        switch (nResult)
        {
        case 0:
            n = nHttp == 404 ? 9 : 0;
            break;
        case 23:
            n = 5;
            break;
        case 42:
            n = 2;
            break;
        case 3:
            n = 4;
            break;
        case 5:
        case 6:
        case 7:
            n = 6;
            break;
        case 28:
            n = 7;
            break;
        case 22:
            n = nHttp == 404 ? 9 : 8;
            break;
        case 37:
            n = 9;
            break;
        default:
            n = 8;
            break;
        }
        nError = n;
        const bool bOk = nError == 0;
        nStatus = nHttp;
        tDone.Get()->Call(bOk, &tResponse);
    }
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412B14E0
{
    Request_1412B14E0* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412B14E0() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412B14E0(const Weak_1412B14E0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412B14E0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Shared_1412B14E0
{
    Request_1412B14E0* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Shared_1412B14E0(const Weak_1412B14E0& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1412B14E0()
    {
        if (pRep)
            pRep->Release();
    }
};
// A transfer is over: keeps its status and what went wrong, and tells the one who asked.
// 0x00000001412B14E0
void sub_00000001412B14E0(Weak_1412B14E0* pRequest, unsigned int nResult)
{
    Shared_1412B14E0 t(*pRequest);
    if (t.pObject)
        t.pObject->Finish(nResult);
}
