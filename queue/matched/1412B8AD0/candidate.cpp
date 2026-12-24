#include <atomic>

struct Target_1412B8AD0;

// The shared pointer's control block.
struct RefCount_1412B8AD0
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

struct WeakPtr_1412B8AD0
{
    Target_1412B8AD0* pObject;                  // 0x00
    RefCount_1412B8AD0* pRep;       // 0x08
};
struct StrongPtr_1412B8AD0
{
    Target_1412B8AD0* pObject = nullptr;
    RefCount_1412B8AD0* pRep = nullptr;

    StrongPtr_1412B8AD0(const WeakPtr_1412B8AD0& tWeak)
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

    ~StrongPtr_1412B8AD0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Target_1412B8AD0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual bool Check();
};

// A request: a value and an empty shared pointer.
struct Request_1412B8AD0
{
    int nValue;                     // 0x00
    void* pObject;                  // 0x08
    RefCount_1412B8AD0* pRep;       // 0x10

    explicit Request_1412B8AD0(int n) : nValue(n), pObject(nullptr), pRep(nullptr) {}
    ~Request_1412B8AD0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Handler_1412B8AD0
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
    virtual bool HandleWith(void* pArg, const Request_1412B8AD0& tRequest);
    virtual bool Handle(void* pArg);
};

class Owner_1412B8AD0
{
public:
    char pad000[0x1E8];             // 0x000
    Handler_1412B8AD0* pHandler;    // 0x1E8
    char pad1F0[0x258 - 0x1F0];
    WeakPtr_1412B8AD0 tTarget;      // 0x258

    bool sub_00000001412B8AD0(void* pArg, int nValue);
};

// Asks the target while it is still alive; otherwise passes the request to the handler.
// 0x00000001412B8AD0
bool Owner_1412B8AD0::sub_00000001412B8AD0(void* pArg, int nValue)
{
    StrongPtr_1412B8AD0 tLocked(tTarget);
    if (tLocked.pObject)
        return tLocked.pObject->Check();
    Handler_1412B8AD0* pSink = pHandler;
    return nValue ? pSink->HandleWith(pArg, Request_1412B8AD0(nValue)) : pSink->Handle(pArg);
}
