#include <atomic>

struct Target_14133F590;

// The shared pointer's control block.
struct RefCount_14133F590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct WeakPtr_14133F590
{
    Target_14133F590* pObject;                  // 0x00
    RefCount_14133F590* pRep;       // 0x08
};
struct StrongPtr_14133F590
{
    Target_14133F590* pObject = nullptr;
    RefCount_14133F590* pRep = nullptr;

    StrongPtr_14133F590(const WeakPtr_14133F590& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_14133F590()
    {
        if (pRep)
            pRep->Release();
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
    WeakPtr_14133F590 tTarget;      // 0x258

    bool sub_000000014133F590(void* pArg, int nValue);
};

// Asks the target while it is still alive; otherwise passes the request to the handler.
// 0x000000014133F590
bool Owner_14133F590::sub_000000014133F590(void* pArg, int nValue)
{
    StrongPtr_14133F590 tLocked(tTarget);
    if (tLocked.pObject)
        return tLocked.pObject->Check();
    Handler_14133F590* pSink = pHandler;
    return nValue ? pSink->HandleWith(pArg, Request_14133F590(nValue)) : pSink->Handle(pArg);
}
