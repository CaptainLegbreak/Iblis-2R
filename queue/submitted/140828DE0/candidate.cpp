// 0x0000000140828DE0  add an empty shared component to the entity: push it on the pool's values, tell the
// pool's sparse set and the delegates, and return it
#include <intrin.h>
#include <new>

class RefCount_140828DE0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_140828DE0
{
    void* pObject;                          // 0x00
    RefCount_140828DE0* pRefCount;          // 0x08

    SharedRef_140828DE0() : pObject(0), pRefCount(0) {}
    SharedRef_140828DE0(void* p, RefCount_140828DE0* r) : pObject(p), pRefCount(r) {}
    SharedRef_140828DE0(SharedRef_140828DE0&& o)  : SharedRef_140828DE0(o.pObject, o.pRefCount)
    {
        o.pObject = 0;
        o.pRefCount = 0;
    }
    ~SharedRef_140828DE0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_140828DE0* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Vector_140828DE0
{
    SharedRef_140828DE0* pFirst;    // 0x00
    SharedRef_140828DE0* pLast;     // 0x08
    SharedRef_140828DE0* pEnd;      // 0x10
};

void sub_00000001408384D0(Vector_140828DE0* pVector, SharedRef_140828DE0* pWhere, SharedRef_140828DE0* pValue);   // 0x00000001408384D0

struct Delegate_140828DE0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_140828DE0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140828DE0 tValues;           // 0x38
    Delegate_140828DE0* pBegin;         // 0x50
    Delegate_140828DE0* pEnd;           // 0x58
};

struct Registry_1405805A0
{
    Pool_140828DE0& Assure();   // 0x00000001405805A0
};

struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x0000000140828DE0
SharedRef_140828DE0* sub_0000000140828DE0(Registry_1405805A0* pRegistry, unsigned int nEntity)
{
    Pool_140828DE0* pPool = &pRegistry->Assure();
    {
        SharedRef_140828DE0 tValue;
        Vector_140828DE0* v = &pPool->tValues;
        if (v->pLast != v->pEnd)
        {
            ::new ((void*)pPool->tValues.pLast) SharedRef_140828DE0(static_cast<SharedRef_140828DE0&&>(tValue));
            ++v->pLast;
        }
        else
            sub_00000001408384D0(v, pPool->tValues.pLast, &tValue);
    }
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pPool), nEntity);
    Delegate_140828DE0* pEnd = pPool->pEnd;
    for (Delegate_140828DE0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pFirst[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
