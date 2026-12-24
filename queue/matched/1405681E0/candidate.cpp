extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)
// The reference counts of a shared object.
class __declspec(novtable) RefCount_1405681E0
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

template <class T> struct SharedRef_1405681E0
{
    T* pObject;            // 0x00
    RefCount_1405681E0* pRefCount;   // 0x08

    SharedRef_1405681E0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1405681E0(T* p, RefCount_1405681E0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1405681E0(const SharedRef_1405681E0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1405681E0(SharedRef_1405681E0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1405681E0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1405681E0* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1405681E0& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1405681E0* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1405681E0& operator=(SharedRef_1405681E0&& o)
    {
        SharedRef_1405681E0 t(static_cast<SharedRef_1405681E0&&>(o));
        Swap(t);
        return *this;
    }
};

struct Object_1405681E0;
typedef SharedRef_1405681E0<Object_1405681E0> Handle_1405681E0;
struct Handle_14090FB40
{
    void* pObject;                          // 0x00
    RefCount_1405681E0* pRep;               // 0x08

    ~Handle_14090FB40()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_140559CD0
{
    Handle_14090FB40 sub_0000000140559CD0(unsigned long long nId, bool bFilter);   // 0x0000000140559CD0
};
struct Context_140544FD0
{
    char unk0x00[0x20];
    Owner_140559CD0* pView;                 // 0x20
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
struct SharedPtr_140097000;
__declspec(noalias) SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
__declspec(noalias) bool sub_00000001405686E0(Owner_140559CD0* pOwner, unsigned long long nId, Handle_1405681E0 tObject, void* pUnused3, void* pUnused4);   // 0x00000001405686E0

struct Emitter_1405681E0
{
    char unk0x00[0xD8];
    unsigned long long nId;                 // 0xD8
};

// Stops what an emitter plays, where the owner still knows it.
// 0x00000001405681E0
void sub_00000001405681E0(Emitter_1405681E0* pEmitter)
{
    if (!pEmitter)
        return;
    Owner_140559CD0* const pOwner = sub_0000000140544FD0()->pView;
    if (!pOwner)
        return;
    Handle_1405681E0 tObject;
    sub_0000000140097000((SharedPtr_140097000*)&tObject, (SharedPtr_140097000*)&(const Handle_14090FB40&)pOwner->sub_0000000140559CD0(pEmitter->nId, true));
    if (tObject.pObject)
        // the last two arguments are unused: the callee never reads them, so their values aren't known
        sub_00000001405686E0(pOwner, pEmitter->nId, tObject, nullptr, nullptr);
}
