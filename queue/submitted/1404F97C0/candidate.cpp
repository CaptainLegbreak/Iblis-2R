extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)
// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404F97C0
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

template <class T> struct SharedRef_1404F97C0
{
    T* pObject;            // 0x00
    RefCount_1404F97C0* pRefCount;   // 0x08

    SharedRef_1404F97C0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404F97C0(T* p, RefCount_1404F97C0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404F97C0(const SharedRef_1404F97C0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404F97C0(SharedRef_1404F97C0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1404F97C0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404F97C0* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1404F97C0& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404F97C0* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1404F97C0& operator=(SharedRef_1404F97C0&& o)
    {
        SharedRef_1404F97C0 t(static_cast<SharedRef_1404F97C0&&>(o));
        Swap(t);
        return *this;
    }
};

struct Object_1404F97C0;
typedef SharedRef_1404F97C0<Object_1404F97C0> Handle_1404F97C0;
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404F97C0* pRep;               // 0x08

    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430
{
    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter, void* pUnused);   // 0x00000001404EB430
    // iblis: differs the definition leaves out its last argument, which it never reads
};
struct Settings_1404D6780
{
    char unk0x00[0x20];
    Owner_1404EB430* pView;                 // 0x20
};
Settings_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
__declspec(noalias) bool sub_00000001404F9CD0(Owner_1404EB430* pOwner, unsigned long long nId, Handle_1404F97C0 tObject, void* pUnused3, void* pUnused4);   // 0x00000001404F9CD0

struct Emitter_1404F97C0
{
    char unk0x00[0xD8];
    unsigned long long nId;                 // 0xD8
};

// Stops what an emitter plays, where the owner still knows it.
// 0x00000001404F97C0
void sub_00000001404F97C0(Emitter_1404F97C0* pEmitter)
{
    if (!pEmitter)
        return;
    Owner_1404EB430* const pOwner = sub_00000001404D6780()->pView;
    if (!pOwner)
        return;
    Handle_1404F97C0 tObject;
    // the last argument of sub_00000001404EB430 is unused: the callee never reads it, so its value isn't known
    sub_00000001400869B0((SharedPtr_1400869B0*)&tObject, (SharedPtr_1400869B0*)&(const Handle_14089E520&)pOwner->sub_00000001404EB430(pEmitter->nId, true, nullptr));
    if (tObject.pObject)
        // the last two arguments are unused: the callee never reads them, so their values aren't known
        sub_00000001404F9CD0(pOwner, pEmitter->nId, tObject, nullptr, nullptr);
}
