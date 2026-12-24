#include <atomic>

struct RefCount_1408F0E80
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
struct Entities_1408F0E80
{
    char pad00[0x10];
    unsigned int* pData;                        // 0x10
    unsigned long long nSize;                   // 0x18
};
struct Shared_1408F0E80
{
    Entities_1408F0E80* p;
    RefCount_1408F0E80* pRep;

    __forceinline Shared_1408F0E80() : p(nullptr), pRep(nullptr) {}
    __forceinline Shared_1408F0E80(Entities_1408F0E80* pObject, RefCount_1408F0E80* pCount) : p(pObject), pRep(pCount) {}
    __forceinline ~Shared_1408F0E80()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Weak_1408F0E80
{
    Entities_1408F0E80* p;                      // 0x00
    RefCount_1408F0E80* pRep;                   // 0x08

    __forceinline Shared_1408F0E80 Lock() const
    {
        Shared_1408F0E80 t;
        RefCount_1408F0E80* pCount = pRep;
        if (pCount && pCount->Lock())
        {
            t.p = p;
            t.pRep = pCount;
        }
        return t;
    }
};
struct Watch_1408F0E80
{
    Weak_1408F0E80 tEntities;                   // 0x00
    bool bAlive;                                // 0x10
};
struct Registry_1404C7FE0;
bool sub_00000001404C7FE0(Registry_1404C7FE0* pRegistry, unsigned int nHandle);   // 0x00000001404C7FE0
void sub_00000001408EBE80(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7, bool bAlive);   // 0x00000001408EBE80

struct Args_1408F0E80
{
    Watch_1408F0E80* pWatch;                    // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
};
struct Closure_1408F0E80
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    Registry_1404C7FE0** ppRegistry;            // 0x20

    void Call(const Args_1408F0E80& tArgs);
};

// Checks again whether any of the watched entities is still there, then goes on with the answer.
// 0x00000001408F0E80
void Closure_1408F0E80::Call(const Args_1408F0E80& tArgs)
{
    Watch_1408F0E80* pWatch = tArgs.pWatch;
    void* pThird = tArgs.p08;
    void* pSecond = tArgs.p10;
    void* pFirst = p00;
    Registry_1404C7FE0* pRegistry = *ppRegistry;
    if (pWatch->bAlive)
    {
        pWatch->bAlive = false;
        Shared_1408F0E80 tEntities = pWatch->tEntities.Lock();
        if (tEntities.p)
        {
            unsigned int* pEnd = tEntities.p->pData + tEntities.p->nSize;
            for (unsigned int* p = tEntities.p->pData; p != pEnd; ++p)
            {
                if (sub_00000001404C7FE0(pRegistry, *p))
                {
                    pWatch->bAlive = true;
                    break;
                }
            }
        }
    }
    sub_00000001408EBE80(pFirst, pSecond, pThird, p08, p10, p18, true, pWatch->bAlive);
}
