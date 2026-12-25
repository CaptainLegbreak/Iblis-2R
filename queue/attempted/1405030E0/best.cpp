// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1405030E0
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses; // 0x08
    long nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef_1405030E0
{
    T* pObject;            // 0x00
    RefCount_1405030E0* pRefCount;   // 0x08

    SharedRef_1405030E0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1405030E0(T* p, RefCount_1405030E0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1405030E0(const SharedRef_1405030E0& o)
    {
        T* q = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            q = nullptr;
        pObject = q;
    } 
    SharedRef_1405030E0(SharedRef_1405030E0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    T* operator->() const { return pObject; }
    ~SharedRef_1405030E0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1405030E0* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1405030E0* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
enum class Entity : unsigned int {};
struct Animation_1405030E0
{
    char a00[0x10];
    Entity* pEntities;                         // 0x10
    unsigned long long nEntities;              // 0x18
    char a20[0x88];
    Entity nEntity;                            // 0xA8
};
typedef SharedRef_1405030E0<Animation_1405030E0> AnimationRef_1405030E0;
struct Unit
{
    char a00[0xD8];
    unsigned long long nId;                    // 0xD8
};
struct Node_1404A44E0
{
    Node_1404A44E0* pNext;                     // 0x00
    unsigned long long nKey;                   // 0x08
    AnimationRef_1405030E0 tValue;                     // 0x10
};
struct Iterator_1404A44E0
{
    Node_1404A44E0* pNode;                     // 0x00
    Node_1404A44E0** ppBucket;                 // 0x08
    Node_1404A44E0** ppEnd;                    // 0x10

    Iterator_1404A44E0(Node_1404A44E0* p, Node_1404A44E0** ppB, Node_1404A44E0** ppE);
};
struct Map_1404A44E0
{
    Node_1404A44E0* FindNode(const unsigned long long& rKey) { const Iterator_1404A44E0 it(sub_00000001404A44E0(rKey)); return it.pNode; }
    Iterator_1404A44E0 sub_00000001404A44E0(const unsigned long long& rKey);   // 0x00000001404A44E0
};
struct Registry_14051FC10;
struct Component_1404E8DB0
{
    Map_1404A44E0 tMap;                        // 0x00
};
Component_1404E8DB0* sub_00000001404E8DB0(Registry_14051FC10* pRegistry, Entity nEntity);   // 0x00000001404E8DB0
using Pool_14051E340 = entt::basic_storage<Entity, int>;
struct Registry_14051E340
{
    Pool_14051E340& Assure();   // 0x000000014051E340

    int* TryGet(const Entity nEntity)
    {
        Pool_14051E340& tPool = Assure();
        return tPool.contains(nEntity) ? &tPool.get(nEntity) : nullptr;
    }
};
struct Registry_1404CC7E0;
struct Component_1404EDD10;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20
struct Registry_1404C7860;
void sub_00000001404F68F0(void* pUnused, unsigned int nEntity, Registry_1404C7860** ppRegistry, int nClass);   // 0x00000001404F68F0
int sub_0000000140502FF0(const int* pDefault, Unit* pUnit);   // 0x0000000140502FF0
Unit* sub_00000001404AEBD0(void* pUnused, Unit* pUnit, unsigned char nComponent);   // 0x00000001404AEBD0
struct Context_1405030E0
{
    void* pRegistry;                           // 0x00
    Registry_14051FC10* Get() const { return static_cast<Registry_14051FC10*>(pRegistry); }
};

inline void SetFlags(unsigned int* pFlags, const unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20(reinterpret_cast<Filter_1408A8A20*>(pFlags));
    }
}
inline Node_1404A44E0* FindNode(Map_1404A44E0& t, unsigned long long const& n) { const Iterator_1404A44E0 it = t.sub_00000001404A44E0(n); return it.pNode; }
inline Node_1404A44E0* FindNode2(Map_1404A44E0& t, unsigned long long const& n) { Iterator_1404A44E0 it = t.sub_00000001404A44E0(n); return it.pNode ? it.pNode : nullptr; }
__forceinline const Node_1404A44E0* const& Ref(const Iterator_1404A44E0& it) { return (const Node_1404A44E0* const&)it.pNode; }
inline Node_1404A44E0* FindNode3(Map_1404A44E0& t, unsigned long long const& n) { const Iterator_1404A44E0& it = t.sub_00000001404A44E0(n); return (Node_1404A44E0*)Ref(it); }
inline Component_1404E8DB0* GetMaps(Context_1405030E0* c, const Animation_1405030E0* a) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), a->nEntity); }
inline Component_1404E8DB0* GetMaps2(const Context_1405030E0& c, const Animation_1405030E0& a) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c.pRegistry), a.nEntity); }
inline Component_1404E8DB0* GetMaps3(Context_1405030E0* c, Entity n) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), n); }
inline Component_1404E8DB0* GetMaps4(const Context_1405030E0& c, Entity n) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c.pRegistry), n); }
__forceinline Component_1404E8DB0* H1(const void*, Entity n, Context_1405030E0* c) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), n); }
__forceinline Component_1404E8DB0* H2(const Animation_1405030E0& a, Context_1405030E0* c) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), a.nEntity); }
__forceinline Component_1404E8DB0* H3(Entity n, Context_1405030E0& c) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c.pRegistry), n); }
__forceinline Component_1404E8DB0* H4(const Animation_1405030E0& a, Context_1405030E0& c) { void*& r = c.pRegistry; return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(r), a.nEntity); }
__forceinline Component_1404E8DB0* H5(const Animation_1405030E0& a, Context_1405030E0& c) { const Entity n = a.nEntity; void* const r = c.pRegistry; return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(r), n); }
__forceinline Component_1404E8DB0* H6(Context_1405030E0& c, const Animation_1405030E0& a) { void* const* const r = &c.pRegistry; return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(*r), a.nEntity); }
__forceinline Component_1404E8DB0* H7(Context_1405030E0 c, const Animation_1405030E0& a) { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c.pRegistry), a.nEntity); }
__forceinline Component_1404E8DB0* H8(Context_1405030E0* const* pp, Animation_1405030E0* const* pa) { Context_1405030E0* const c = *pp; const Entity n = (*pa)->nEntity; return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), n); }
// The function object that is called for each of a unit's body parts.
struct Visitor_1405030E0
{
    void* p00;                                 // 0x00
    Unit* const* ppUnit;                       // 0x08
    const bool* pbOwn;                         // 0x10
    Context_1405030E0* const* ppContext;               // 0x18
    Animation_1405030E0* const* ppAnimation;           // 0x20
    Owner_1404EB430* pOwner;                   // 0x28
    const int* pDefault;                       // 0x30
    const int* pValue;                         // 0x38
    const bool* pbScale;                       // 0x40
    const bool* pbShow;                        // 0x48

    AnimationRef_1405030E0 Find(const Unit* pItem) const
    {
        if (*pbOwn)
        {
            Component_1404E8DB0* const p = H5(**ppAnimation, **ppContext);
            if (!p)
                return AnimationRef_1405030E0();
            Node_1404A44E0* const pNode = FindNode2(p->tMap, pItem->nId);
            if (!pNode)
                return AnimationRef_1405030E0();
            return pNode->tValue;
        }
        else
        {
            AnimationRef_1405030E0 t;
            {
                Handle_14089E520 tNew;
                sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&t), reinterpret_cast<SharedPtr_1400869B0*>(sub_00000001404EB430(pOwner, &tNew, pItem->nId, true, nullptr)));
            }
            return t;
        }
    }
    AnimationRef_1405030E0 FindOwn(const Unit* pItem) const
    {
            Component_1404E8DB0* const p = sub_00000001404E8DB0(static_cast<Registry_14051FC10*>((**ppContext).pRegistry), (*ppAnimation)->nEntity);
            if (!p)
                return AnimationRef_1405030E0();
            const Iterator_1404A44E0 it = p->tMap.sub_00000001404A44E0(pItem->nId);
            if (!it.pNode)
                return AnimationRef_1405030E0();
            return it.pNode->tValue;
    }
    Component_1404E8DB0* Maps(const Animation_1405030E0& a, Context_1405030E0& c) const { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c.pRegistry), a.nEntity); }
    Component_1404E8DB0* Maps2(Entity n, Context_1405030E0* c) const { return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), n); }
    Component_1404E8DB0* Maps3() const { Context_1405030E0* const& c = *ppContext; Animation_1405030E0* const& a = *ppAnimation; return sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(c->pRegistry), a->nEntity); }
    AnimationRef_1405030E0 FindOther(const Unit* pItem) const
    {
        AnimationRef_1405030E0 t;
        if (pItem)
            {
                Handle_14089E520 tNew;
                sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&t), reinterpret_cast<SharedPtr_1400869B0*>(sub_00000001404EB430(pOwner, &tNew, pItem->nId, true, nullptr)));
            }
        return t;
    }
    void sub_00000001405030E0(unsigned char nComponent) const;
};

// Gives the entities of the item on a body part the caller's value, and shows or hides them.
// 0x00000001405030E0
void Visitor_1405030E0::sub_00000001405030E0(unsigned char nComponent) const
{
    Unit* const pItem = sub_00000001404AEBD0(const_cast<Visitor_1405030E0*>(this), *ppUnit, nComponent);
    if (!pItem)
        return;
    const AnimationRef_1405030E0 t = Find(pItem);
    if (t.pObject)
    {
        const int nClass = sub_0000000140502FF0(pDefault, pItem);
        for (const Entity *p = t.pObject->pEntities, *pEnd = p + t.pObject->nEntities; p != pEnd; ++p)
        {
            const Entity nEntity = *p;
            int* const pnValue = static_cast<Registry_14051E340*>((*ppContext)->pRegistry)->TryGet(nEntity);
            if (pnValue)
                *pnValue = *pValue;
            if (*pbScale)
                sub_00000001404F68F0(nullptr, (unsigned int)nEntity, reinterpret_cast<Registry_1404C7860**>(*ppContext), nClass);
            Component_1404EDD10* const pVisual = sub_00000001404EDD10(static_cast<Registry_1404CC7E0*>((*ppContext)->pRegistry), nEntity);
            if (pVisual)
            {
                unsigned int* const pFlags = *reinterpret_cast<unsigned int**>(pVisual);
                if (!*pbShow)
                    SetFlags(pFlags, *pFlags | 0x80000000);
                else
                    SetFlags(pFlags, *pFlags & 0x7FFFFFFF);
            }
        }
    }
}
