// 0x00000001407B7CA0  add an empty shared component to the entity: push it on the pool's values, tell the
// pool's sparse set and the delegates, and return it
#include <intrin.h>
#include <new>

class RefCount_1407B7CA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_1407B7CA0
{
    void* pObject;                          // 0x00
    RefCount_1407B7CA0* pRefCount;          // 0x08

    SharedRef_1407B7CA0() : pObject(0), pRefCount(0) {}
    SharedRef_1407B7CA0(void* p, RefCount_1407B7CA0* r) : pObject(p), pRefCount(r) {}
    SharedRef_1407B7CA0(SharedRef_1407B7CA0&& o)  : SharedRef_1407B7CA0(o.pObject, o.pRefCount)
    {
        o.pObject = 0;
        o.pRefCount = 0;
    }
    ~SharedRef_1407B7CA0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1407B7CA0* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Vector_1407B7CA0
{
    SharedRef_1407B7CA0* pFirst;    // 0x00
    SharedRef_1407B7CA0* pLast;     // 0x08
    SharedRef_1407B7CA0* pEnd;      // 0x10
};

void sub_00000001407C7310(Vector_1407B7CA0* pVector, SharedRef_1407B7CA0* pWhere, SharedRef_1407B7CA0* pValue);   // 0x00000001407C7310

struct Delegate_1407B7CA0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_1407B7CA0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1407B7CA0 tValues;           // 0x38
    Delegate_1407B7CA0* pBegin;         // 0x50
    Delegate_1407B7CA0* pEnd;           // 0x58
};

struct Registry_140511B90
{
    Pool_1407B7CA0& Assure();   // 0x0000000140511B90
};

struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x00000001407B7CA0
SharedRef_1407B7CA0* sub_00000001407B7CA0(Registry_140511B90* pRegistry, unsigned int nEntity)
{
    Pool_1407B7CA0* pPool = &pRegistry->Assure();
    {
        SharedRef_1407B7CA0 tValue;
        Vector_1407B7CA0* v = &pPool->tValues;
        if (v->pLast != v->pEnd)
        {
            ::new ((void*)pPool->tValues.pLast) SharedRef_1407B7CA0(static_cast<SharedRef_1407B7CA0&&>(tValue));
            ++v->pLast;
        }
        else
            sub_00000001407C7310(v, pPool->tValues.pLast, &tValue);
    }
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(pPool), nEntity);
    Delegate_1407B7CA0* pEnd = pPool->pEnd;
    for (Delegate_1407B7CA0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pFirst[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
