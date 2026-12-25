extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

enum class Entity : unsigned int {};
struct Registry_1404DA110;
struct Registry_140511600;

struct Resource_1408AAD30
{
    char a00[0x8];
    void* pKey;                                // 0x08
    char a10[0xB4];
    long volatile nReferences;                 // 0xC4

    void AddRef() { _InterlockedExchangeAdd(&nReferences, 1); }
    void Release();   // 0x00000001408AAD30
};
struct ResourceRef_1404DD490
{
    Resource_1408AAD30* p;                     // 0x00

    ResourceRef_1404DD490(Resource_1408AAD30* q) : p(q) { if (p) p->AddRef(); }
    ResourceRef_1404DD490(const ResourceRef_1404DD490& t) : p(t.p) { if (p) p->AddRef(); }
    ~ResourceRef_1404DD490() { p->Release(); }
    Resource_1408AAD30* operator->() const { return p; }
};
struct Node_1408BC4F0
{
    void* p00;                                 // 0x00
    Resource_1408AAD30* pResource;             // 0x08
    char a10[0x10];
    void* pSource;                                 // 0x20
};
struct Component_1404DD2E0
{
    Node_1408BC4F0* pNode;                     // 0x00

    void Reset();   // 0x0000000140894290
};
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Node_1408BC4F0* sub_000000014080AE50(Instance_14152C930* pInstance, void* pKey, void** ppOut);   // 0x000000014080AE50
// iblis: differs the third argument is an address; the other declarations take a struct that holds it

struct Animation_1404DD490
{
    char a00[0xAC];
    unsigned int nAC;                          // 0xAC
};
struct Source_1404DD490
{
    char a00[0xD8];
    unsigned long long nId;                    // 0xD8
};
struct Component_1404DD630
{
    void* p00;                                 // 0x00
    Source_1404DD490* pId;                     // 0x08
};
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404DD490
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

template <class T> struct SharedRef_1404DD490
{
    T* pObject;            // 0x00
    RefCount_1404DD490* pRefCount;   // 0x08

    SharedRef_1404DD490() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404DD490(T* p, RefCount_1404DD490* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404DD490(const SharedRef_1404DD490& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404DD490(SharedRef_1404DD490&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1404DD490()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404DD490* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1404DD490& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404DD490* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1404DD490& operator=(SharedRef_1404DD490&& o)
    {
        SharedRef_1404DD490 t(static_cast<SharedRef_1404DD490&&>(o));
        Swap(t);
        return *this;
    }
};

typedef SharedRef_1404DD490<Animation_1404DD490> Handle_1404DD490;
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404DD490* pRep;               // 0x08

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
struct Context_1404D6780
{
    char a00[0x20];
    Owner_1404EB430* pView;                    // 0x20
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct sub_00000001400360C0_StringData;
extern sub_00000001400360C0_StringData* g_0000000141D27768;   // 0x0000000141D27768
void sub_00000001408E0E50(Node_1408BC4F0* pNode, sub_00000001400360C0_StringData** pName, unsigned int nValue);   // 0x00000001408E0E50
inline Node_1408BC4F0* MakeNode(Instance_14152C930* pInstance, void* pKey) { void* pOut = nullptr; return sub_000000014080AE50(pInstance, pKey, &pOut); }

// The animation that a source plays now.
inline Handle_1404DD490 GetAnimation(Owner_1404EB430* pOwner, const Source_1404DD490* pSource)
{
    Handle_1404DD490 t;
    if (pSource)
        sub_00000001400869B0((SharedPtr_1400869B0*)&t, (SharedPtr_1400869B0*)&(const Handle_14089E520&)pOwner->sub_00000001404EB430(pSource->nId, true, nullptr));
    return t;
}
// Makes the entity's model again from its resource, with the animation that it had.
// 0x00000001404DD490
void sub_00000001404DD490(Entity nEntity, void* pRegistry)
{
    Component_1404DD2E0* const p = sub_00000001404DD2E0(static_cast<Registry_1404DA110*>(pRegistry), nEntity);
    if (!p)
        return;
    const ResourceRef_1404DD490 pResource(p->pNode->pResource);
    void* const pOldSource = p->pNode->pSource;
    p->Reset();
    Instance_14152C930* const pInstance = sub_00000001407EA880();
    p->pNode = MakeNode(pInstance, pResource->pKey);
    Component_1404DD630* const q = sub_00000001404DD630(static_cast<Registry_140511600*>(pRegistry), nEntity);
    if (q && q->pId)
    {
        Context_1404D6780* const pContext = sub_00000001404D6780();
        const Handle_1404DD490 t = GetAnimation(pContext->pView, q->pId);
        if (t.pObject)
            sub_00000001408E0E50(p->pNode, &g_0000000141D27768, t.pObject->nAC);
    }
    p->pNode->pSource = pOldSource;
}
