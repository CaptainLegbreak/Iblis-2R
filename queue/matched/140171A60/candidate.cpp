extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_140171A60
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

template <class T> struct SharedRef_140171A60
{
    T* pObject;            // 0x00
    RefCount_140171A60* pRefCount;   // 0x08

    SharedRef_140171A60() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_140171A60(T* p, RefCount_140171A60* c) : pObject(p), pRefCount(c) {}
    SharedRef_140171A60(const SharedRef_140171A60& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_140171A60(SharedRef_140171A60&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    T* operator->() const { return pObject; }
    ~SharedRef_140171A60()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_140171A60* const p = pRefCount;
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
    RefCount_140171A60* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430
{
    // The last argument is one that the callee never reads; its value is not known.
    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
};
struct Entry_140886EC0;
struct Array_140886EC0;
Entry_140886EC0* sub_0000000140886EC0(Array_140886EC0* pArray, const unsigned int* pKey);   // 0x0000000140886EC0
struct Clip_140171A60
{
    char a00[0x38];
    int nKind;                                 // 0x38
};
typedef SharedRef_140171A60<Clip_140171A60> ClipRef_140171A60;
struct Item_140171A60
{
    void* p00;                                 // 0x00
    int nType;                                 // 0x08
    char a0C[0x34];
    ClipRef_140171A60* pClips;                         // 0x40
    unsigned long long nClips;                 // 0x48
};
struct ItemRef_140171A60
{
    Item_140171A60* p;                                 // 0x00
    void* pRefCount;                           // 0x08
};
struct Items_140171A60
{
    ItemRef_140171A60* pData;                          // 0x00
    unsigned long long nCount;                 // 0x08

    ItemRef_140171A60* begin() const { return pData; }
    ItemRef_140171A60* end() const { return pData + nCount; }
};
struct Entry_140171A60
{
    unsigned int nKey;                         // 0x00
    char a04[4];
    Items_140171A60 tItems;                            // 0x08
    char a18[0x48];
};
struct Entries_140171A60
{
    Entry_140171A60* pData;                            // 0x00
    unsigned long long nCount;                 // 0x08

    Entry_140171A60* end() const { return pData + nCount; }
    Entry_140171A60* Find(const unsigned int& nKey)
    {
        Entry_140171A60* const pEnd = end();
        Entry_140171A60* const p = reinterpret_cast<Entry_140171A60*>(sub_0000000140886EC0(reinterpret_cast<Array_140886EC0*>(this), &nKey));
        return p != pEnd && !(nKey < p->nKey) ? p : pEnd;
    }
};
struct Array_14152D190;
extern Array_14152D190 g_0000000141C1DAD0;   // 0x0000000141C1DAD0
struct Resource_1408869A0
{
    char a00[0xC4];
    long volatile nUses;                       // 0xC4
    // Atomic: the loader (0x1407CE280) stores this byte with a locked `xchg` at 0x1407CE7A7 and takes a use of the same
    // object at +0xC4 with `lock xadd` at 0x1407CE796, right before it gives it to this type's Release (0x1408869A0).
    volatile unsigned char nState;             // 0xC8
    char aC9[7];
    Entries_140171A60 tEntries;                        // 0xD0

    void AddRef() { _InterlockedExchangeAdd(&nUses, 1); }
    void Release();   // 0x00000001408869A0
    const Items_140171A60& GetItems(const unsigned int& nKey)
    {
        if (nState == 4)
        {
            Entry_140171A60* const pEnd = tEntries.end();
            Entry_140171A60* const p = reinterpret_cast<Entry_140171A60*>(sub_0000000140886EC0(reinterpret_cast<Array_140886EC0*>(&tEntries), &nKey));
            if (p != pEnd && !(nKey < p->nKey))
                return p->tItems;
        }
        return reinterpret_cast<const Items_140171A60&>(g_0000000141C1DAD0);
    }
};
struct ResourceRef_140171A60
{
    Resource_1408869A0* p;                     // 0x00

    ResourceRef_140171A60(Resource_1408869A0* q) : p(q) { if (p) p->AddRef(); }
    ~ResourceRef_140171A60() { if (p) p->Release(); }
    Resource_1408869A0* operator->() const { return p; }
};
struct Component_140171CB0
{
    char a00[0x44];
    unsigned int nKey;                         // 0x44
    char a48[0x10];
    Resource_1408869A0* pResource;             // 0x58
};
struct Registry_140174060;
enum class Entity : unsigned int {};
Component_140171CB0* sub_0000000140171CB0(Registry_140174060* pRegistry, Entity nEntity);   // 0x0000000140171CB0
struct Animation_140171A60
{
    void* p00;                                 // 0x00
    Registry_140174060* pRegistry;             // 0x08
    char a10[0x98];
    Entity nEntity;                            // 0xA8
};
typedef SharedRef_140171A60<Animation_140171A60> AnimationRef_140171A60;
struct Source_140171A60
{
    char a00[0xD8];
    unsigned long long nId;                    // 0xD8
};
struct Settings_1404D6780
{
    char a00[0x20];
    Owner_1404EB430* pView;                    // 0x20
};
Settings_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

// The animation that a source plays now.
inline AnimationRef_140171A60 GetAnimation(Owner_1404EB430* pOwner, const Source_140171A60* pSource)
{
    AnimationRef_140171A60 t;
    if (pSource)
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&t), (SharedPtr_1400869B0*)(&(const Handle_14089E520&)pOwner->sub_00000001404EB430(pSource->nId, true, nullptr)));
    return t;
}
inline int GetKind(const Item_140171A60* pItem) { return ClipRef_140171A60(pItem->pClips[0])->nKind; }
inline bool IsKind(const Item_140171A60* pItem, int n) { const ClipRef_140171A60 t(pItem->pClips[0]); return t->nKind == n; }
__forceinline bool HasClip(const Component_140171CB0* p)
{
    const ResourceRef_140171A60 pResource(p->pResource);
    for (const ItemRef_140171A60& tItem : pResource->GetItems(p->nKey))
    {
        Item_140171A60* const pItem = tItem.p;
        if (pItem->nType == 0xCD8C59F && pItem->nClips > 0)
        {
            if (ClipRef_140171A60(pItem->pClips[0])->nKind == 1)
                return true;
        }
    }
    return false;
}
__forceinline bool HasClip(const Animation_140171A60* t)
{
    if (!t)
        return false;
    const Component_140171CB0* const p = sub_0000000140171CB0(t->pRegistry, t->nEntity);
    if (!p)
        return false;
    if (!p->pResource)
        return false;
    return HasClip(p);
}
// Whether the animation that a source plays has a clip of kind 1.
// 0x0000000140171A60
bool sub_0000000140171A60(const Source_140171A60* pSource)
{
    if (!pSource)
        return false;
    Owner_1404EB430* const pOwner = sub_00000001404D6780()->pView;
    if (!pOwner)
        return false;
    const AnimationRef_140171A60 t = GetAnimation(pOwner, pSource);
    if (t.pObject)
    {
        const Component_140171CB0* const p = sub_0000000140171CB0(t.pObject->pRegistry, t.pObject->nEntity);
        if (p && p->pResource)
            return HasClip(p);
    }
    return false;
}
