// iblis: std:c++17
#include <atomic>

inline int Decrement(std::atomic<int>& n) { const int nBefore = n.fetch_sub(1); return nBefore - 1; }
// The reference counts of a shared object.
class __declspec(novtable) RefCount
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool IncrementIfNonZero()
    {
        int nCount = nUses.load(std::memory_order_acquire);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    // The same for a weak reference that wants to become a strong one.
    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_weak(nCount, nCount + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (Decrement(nWeaks) == 0)
                DeleteThis();
        }
    }
};
template <class T> struct WeakRef
{
    T* pObject;                             // 0x00
    RefCount* pRefCount;                    // 0x08
};
template <class T> struct SharedRef
{
    T* pObject;                             // 0x00
    RefCount* pRefCount;                    // 0x08

    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    explicit SharedRef(const WeakRef<T>& o) : pObject(nullptr), pRefCount(nullptr)
    {
        RefCount* const p = o.pRefCount;
        if (!p || !p->Lock())
            return;
        pObject = o.pObject;
        pRefCount = p;
    }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    T* operator->() const { return pObject; }
    explicit operator bool() const { return pObject != nullptr; }
};

// Something that is drawn, and the units that take part in it.
struct Target
{
    char a00[0xD0];
    const unsigned int* pUnits;             // 0xD0
    unsigned long long nUnits;              // 0xD8

    const unsigned int* begin() const { return pUnits; }
    const unsigned int* end() const { return pUnits + nUnits; }
};
struct sub_0000000140036260_StringData;
extern sub_0000000140036260_StringData* g_0000000141D277E0;   // 0x0000000141D277E0
void sub_0000000140511A20(SharedRef<Target> tTarget, void* pProperty, bool tValue);   // 0x0000000140511A20

struct TargetNode
{
    TargetNode* pNext;                      // 0x00
    unsigned int nKey;                      // 0x08
    SharedRef<Target> tTarget;              // 0x10
};
inline unsigned long long Hash(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}
struct TargetMap
{
    unsigned long long nBuckets;            // 0x00
    TargetNode** ppBuckets;                 // 0x08

    const TargetNode* Find(unsigned int nKeyIn) const
    {
        const unsigned int& nKey = nKeyIn;
        if (!ppBuckets)
            return nullptr;
        TargetNode** pp = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (TargetNode* p = *pp; p; p = *pp)
        {
            if (nKey == p->nKey)
                break;
            pp = &p->pNext;
        }
        return *pp;
    }
};
struct Component_1404DD8A0
{
    char a00[0x48];
    WeakRef<Target> tTarget;                // 0x48
    char a58[0x08];
};
struct Registry_140511810;
enum class Entity : unsigned int {};
Component_1404DD8A0* sub_00000001404DD8A0(Registry_140511810* pRegistry, Entity nEntity);   // 0x00000001404DD8A0

struct World_1404DD6A0
{
    Registry_140511810* pRegistry;          // 0x00
};
struct Translation_1404DD6A0
{
    char a000[0xF58];
    TargetMap tTargets;                     // 0xF58

    void ClearHighlight(const World_1404DD6A0& tWorld, Entity nEntity) const;
#define ARGS Entity nEntity
};

// Takes the highlight off what an entity shows, and off every unit that belongs to it.
// 0x00000001404DD6A0
void Translation_1404DD6A0::ClearHighlight(const World_1404DD6A0& tWorld, ARGS) const
{
    const Component_1404DD8A0* const pComponent = sub_00000001404DD8A0(tWorld.pRegistry, nEntity);
    if (!pComponent)
        return;
    const SharedRef<Target> tTarget(pComponent->tTarget);
    if (!tTarget)
        return;
    sub_0000000140511A20(tTarget, &g_0000000141D277E0, false);
    for (const unsigned int nUnit : *tTarget.pObject)
    {
        if (const TargetNode* const pNode = tTargets.Find(nUnit))
            sub_0000000140511A20(pNode->tTarget, &g_0000000141D277E0, false);
    }
}
