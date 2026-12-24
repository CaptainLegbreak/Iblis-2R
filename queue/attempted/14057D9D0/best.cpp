#include <intrin.h>
struct RefCount_14089E520{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct Member20_14050F630;
Member20_14050F630* sub_00000001400869B0(Member20_14050F630*,Member20_14050F630*); // 0x00000001400869B0
struct Shared_14050BD00{void*p;RefCount_14089E520*c;Shared_14050BD00(Shared_14050BD00&&o):p(o.p),c(o.c){o.p=nullptr;o.c=nullptr;}Shared_14050BD00&operator=(Shared_14050BD00&&o){sub_00000001400869B0(reinterpret_cast<Member20_14050F630*>(this),reinterpret_cast<Member20_14050F630*>(&o));return *this;}~Shared_14050BD00(){if(c&&_InterlockedExchangeAdd(&c->nUses,-1)==1){auto q=c;q->Destroy();long n=_InterlockedExchangeAdd(&q->nWeaks,-1);if(n-1==0)c->DeleteThis();}}
    Shared_14050BD00() : p(nullptr), c(nullptr) {}
};

// The shared pointer the cache hands back (its destructor keeps the count block in a local).
struct SharedResult_14057D9D0
{
    void* p;
    RefCount_14089E520* c;
    ~SharedResult_14057D9D0()
    {
        RefCount_14089E520* q = c;
        if (q && _InterlockedExchangeAdd(&q->nUses, -1) == 1)
        {
            q->Destroy();
            if (_InterlockedExchangeAdd(&q->nWeaks, -1) == 1)
                q->DeleteThis();
        }
    }
};

struct Registry_1404C7FE0;
bool sub_0000000140177460(Registry_1404C7FE0* pRegistry, unsigned int nHandle);   // 0x0000000140177460
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct World_14057D9D0
{
    char pad00[0x68];
    Registry_1404C7FE0* pRegistry;          // 0x68
};

struct Instance_14057D9D0
{
    char pad00[0xA8];
    unsigned int nHandle;                   // 0xA8
};

struct Cache_14057D9D0
{
    SharedResult_14057D9D0 Find(void* pKey, bool bCreate);   // 0x00000001404EB430
};

struct Context_14057D9D0
{
    char pad00[0x20];
    Cache_14057D9D0* pCache;                // 0x20
};
Context_14057D9D0* sub_00000001404D6780(void* pArg);   // 0x00000001404D6780

struct Unit_14057D9D0
{
    char pad00[0xD8];
    void* pKey;                             // 0xD8
};

// Whether the unit has no live instance in the cache: true when it has none, or its handle is no longer valid.
// 0x000000014057D9D0
bool sub_000000014057D9D0(void* pArg, Unit_14057D9D0* pUnit)
{
    Context_14057D9D0* pContext = sub_00000001404D6780(pArg);
    Shared_14050BD00 tInstance;
    bool bResult;
    if (pUnit)
    {
        sub_00000001400869B0(reinterpret_cast<Member20_14050F630*>(&tInstance), reinterpret_cast<Member20_14050F630*>(&pContext->pCache->Find(pUnit->pKey, true)));
    }
    Instance_14057D9D0* pInstance = (Instance_14057D9D0*)tInstance.p;
    if (pInstance && sub_0000000140177460(((World_14057D9D0*)sub_000000014066B4D0())->pRegistry, pInstance->nHandle))
        bResult = false;
    else
        bResult = true;
    return bResult;
}
