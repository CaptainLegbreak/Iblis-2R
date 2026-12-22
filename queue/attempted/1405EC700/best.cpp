#include <intrin.h>
struct RefCount_14090FB40{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct Member20_14057E040;
Member20_14057E040* sub_0000000140097000(Member20_14057E040*,Member20_14057E040*); // 0x0000000140097000
struct Shared_14057A710{void*p;RefCount_14090FB40*c;Shared_14057A710(Shared_14057A710&&o):p(o.p),c(o.c){o.p=nullptr;o.c=nullptr;}Shared_14057A710&operator=(Shared_14057A710&&o){sub_0000000140097000(reinterpret_cast<Member20_14057E040*>(this),reinterpret_cast<Member20_14057E040*>(&o));return *this;}~Shared_14057A710(){if(c&&_InterlockedExchangeAdd(&c->nUses,-1)==1){auto q=c;q->Destroy();long n=_InterlockedExchangeAdd(&q->nWeaks,-1);if(n-1==0)c->DeleteThis();}}
    Shared_14057A710() : p(nullptr), c(nullptr) {}
};

// The shared pointer the cache hands back (its destructor keeps the count block in a local).
struct SharedResult_1405EC700
{
    void* p;
    RefCount_14090FB40* c;
    ~SharedResult_1405EC700()
    {
        RefCount_14090FB40* q = c;
        if (q && _InterlockedExchangeAdd(&q->nUses, -1) == 1)
        {
            q->Destroy();
            if (_InterlockedExchangeAdd(&q->nWeaks, -1) == 1)
                q->DeleteThis();
        }
    }
};

struct Registry_140536880;
bool sub_00000001401B4DB0(Registry_140536880* pRegistry, unsigned int nHandle);   // 0x00000001401B4DB0
void* sub_00000001406DB100();   // 0x00000001406DB100

struct World_1405EC700
{
    char pad00[0x68];
    Registry_140536880* pRegistry;          // 0x68
};

struct Instance_1405EC700
{
    char pad00[0xA8];
    unsigned int nHandle;                   // 0xA8
};

struct Cache_1405EC700
{
    SharedResult_1405EC700 Find(void* pKey, bool bCreate);   // 0x0000000140559CD0
};

struct Context_1405EC700
{
    char pad00[0x20];
    Cache_1405EC700* pCache;                // 0x20
};
Context_1405EC700* sub_0000000140544FD0(void* pArg);   // 0x0000000140544FD0

struct Unit_1405EC700
{
    char pad00[0xD8];
    void* pKey;                             // 0xD8
};

// Whether the unit has no live instance in the cache: true when it has none, or its handle is no longer valid.
// 0x00000001405EC700
bool sub_00000001405EC700(void* pArg, Unit_1405EC700* pUnit)
{
    Context_1405EC700* pContext = sub_0000000140544FD0(pArg);
    Shared_14057A710 tInstance;
    bool bResult;
    if (pUnit)
    {
        sub_0000000140097000(reinterpret_cast<Member20_14057E040*>(&tInstance), reinterpret_cast<Member20_14057E040*>(&pContext->pCache->Find(pUnit->pKey, true)));
    }
    Instance_1405EC700* pInstance = (Instance_1405EC700*)tInstance.p;
    if (pInstance && sub_00000001401B4DB0(((World_1405EC700*)sub_00000001406DB100())->pRegistry, pInstance->nHandle))
        bResult = false;
    else
        bResult = true;
    return bResult;
}
