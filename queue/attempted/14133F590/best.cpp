extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)

// A shared_ptr control block: uses at 8, weak references at 0xC.
struct RefCount_14133F590
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }

    void DecrementWeak()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }

    void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            DecrementWeak();
        }
    }
};

struct Target_14133F590
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual bool Check();
};

// A request: a value and an empty shared pointer.
struct Request_14133F590
{
    int nValue;                     // 0x00
    void* pObject;                  // 0x08
    RefCount_14133F590* pRep;       // 0x10

    explicit Request_14133F590(int n) : nValue(n), pObject(nullptr), pRep(nullptr) {}
    ~Request_14133F590()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Handler_14133F590
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual bool HandleWith(void* pArg, const Request_14133F590& tRequest);
    virtual bool Handle(void* pArg);
};

class Owner_14133F590
{
public:
    char pad000[0x1E8];             // 0x000
    Handler_14133F590* pHandler;    // 0x1E8
    char pad1F0[0x258 - 0x1F0];
    Target_14133F590* pTarget;      // 0x258  weak pointer
    RefCount_14133F590* pShared;    // 0x260

    bool sub_000000014133F590(void* pArg, int nValue);
};

// Asks the target while it is still alive; otherwise passes the request to the handler.
// 0x000000014133F590
bool Owner_14133F590::sub_000000014133F590(void* pArg, int nValue)
{
    RefCount_14133F590* pRep = pShared;
    if (pRep && !pRep->IncrementIfNonZero())
        pRep = nullptr;
    bool bResult;
    if (pRep && pTarget)
        bResult = pTarget->Check();
    else
        bResult = nValue ? pHandler->HandleWith(pArg, Request_14133F590(nValue)) : pHandler->Handle(pArg);
    if (pRep)
        pRep->Release();
    return bResult;
}
