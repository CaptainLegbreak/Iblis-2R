#include <atomic>

struct RefCount_140963B50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                     // 0x08
    std::atomic<int> nWeaks;                    // 0x0C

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
            int nOld = nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};
struct Entities_140963B50
{
    char pad00[0x10];
    unsigned int* pData;                        // 0x10
    unsigned long long nSize;                   // 0x18
};
struct Shared_140963B50
{
    Entities_140963B50* p;
    RefCount_140963B50* pRep;

    __forceinline Shared_140963B50() : p(nullptr), pRep(nullptr) {}
    __forceinline Shared_140963B50(Entities_140963B50* pObject, RefCount_140963B50* pCount) : p(pObject), pRep(pCount) {}
    __forceinline ~Shared_140963B50()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Weak_140963B50
{
    Entities_140963B50* p;                      // 0x00
    RefCount_140963B50* pRep;                   // 0x08

    __forceinline Shared_140963B50 Lock() const
    {
        Shared_140963B50 t;
        RefCount_140963B50* pCount = pRep;
        if (pCount && pCount->Lock())
        {
            t.p = p;
            t.pRep = pCount;
        }
        return t;
    }
};
struct Watch_140963B50
{
    Weak_140963B50 tEntities;                   // 0x00
    bool bAlive;                                // 0x10
};
struct Registry_140536880;
bool sub_0000000140536880(Registry_140536880* pRegistry, unsigned int nHandle);   // 0x0000000140536880
void sub_000000014095EB50(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7, bool bAlive);   // 0x000000014095EB50

struct Args_140963B50
{
    Watch_140963B50* pWatch;                    // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
struct Closure_140963B50
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    Registry_140536880** ppRegistry;            // 0x20

    void Call(const Args_140963B50& tArgs);
};

// Checks again whether any of the watched entities is still there, then goes on with the answer.
// 0x0000000140963B50
void Closure_140963B50::Call(const Args_140963B50& tArgs)
{
    Watch_140963B50* pWatch = tArgs.pWatch;
    void* pThird = tArgs.p08;
    void* pSecond = tArgs.p10;
    void* pFirst = p00;
    Registry_140536880* pRegistry = *ppRegistry;
    if (pWatch->bAlive)
    {
        pWatch->bAlive = false;
        Shared_140963B50 tEntities = pWatch->tEntities.Lock();
        if (tEntities.p)
        {
            unsigned int* pEnd = tEntities.p->pData + tEntities.p->nSize;
            for (unsigned int* p = tEntities.p->pData; p != pEnd; ++p)
            {
                if (sub_0000000140536880(pRegistry, *p))
                {
                    pWatch->bAlive = true;
                    break;
                }
            }
        }
    }
    sub_000000014095EB50(pFirst, pSecond, pThird, p08, p10, p18, true, pWatch->bAlive);
}
