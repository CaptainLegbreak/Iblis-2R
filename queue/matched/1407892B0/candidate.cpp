// Sets a shared-reference property through its descriptor's delegates: the validator may refuse the new value; when
// change listeners are set, the old value is kept, the new one stored, and either listener refusing puts the old
// value back. Returns whether the value was stored.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};

void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct HeldRef_1407892B0 : SharedRef_00000001405A5060
{
    HeldRef_1407892B0() { pShared = nullptr; }
    ~HeldRef_1407892B0()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

template <typename F>
struct Callback_1407892B0
{
    long long nOffset;
    F pfn;

    bool IsSet() const { return nOffset || pfn; }
    template <typename... A>
    bool operator()(char* pObject, A... args) const
    {
        char* pTarget = pObject + nOffset;
        F pfnCall = pfn;
        return pfnCall(pTarget, args...);
    }
};

struct Desc_1407892B0
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_1407892B0<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_1407892B0<bool (*)(void*, const SharedRef_00000001405A5060*)> tOnChangedFrom;       // 0x18
    Callback_1407892B0<bool (*)(void*, const SharedRef_00000001405A5060*, bool)> tValidate;      // 0x28
};

struct Context_1407892B0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407892B0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407892B0* pDesc, const SharedRef_00000001405A5060* pNew, Context_1407892B0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, false))
        return false;
    return true;
}

// 0x00000001407892B0
bool sub_00000001407892B0(const SharedRef_00000001405A5060* pNew, SharedRef_00000001405A5060* pTarget, Context_1407892B0* pContext)
{
    Desc_1407892B0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    HeldRef_1407892B0 tOld;
    if (!pDesc->tOnChangedFrom.IsSet() && !pDesc->tOnChanged.IsSet())
    {
        sub_00000001405AD780(pTarget, pNew->pShared);
        return true;
    }
    sub_00000001405AD780(&tOld, pTarget->pShared);
    sub_00000001405AD780(pTarget, pNew->pShared);
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const SharedRef_00000001405A5060*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    sub_00000001405AD780(pTarget, tOld.pShared);
    return false;
}
