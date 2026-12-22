// Sets a shared-reference property through its descriptor's delegates: the validator may refuse the new value; when
// change listeners are set, the old value is kept, the new one stored, and either listener refusing puts the old
// value back. Returns whether the value was stored.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct HeldRef_1407FA3D0 : SharedRef_0000000140614050
{
    HeldRef_1407FA3D0() { pShared = nullptr; }
    ~HeldRef_1407FA3D0()
    {
        Shared_0000000140614050* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

template <typename F>
struct Callback_1407FA3D0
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

struct Desc_1407FA3D0
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_1407FA3D0<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_1407FA3D0<bool (*)(void*, const SharedRef_0000000140614050*)> tOnChangedFrom;       // 0x18
    Callback_1407FA3D0<bool (*)(void*, const SharedRef_0000000140614050*, bool)> tValidate;      // 0x28
};

struct Context_1407FA3D0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407FA3D0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407FA3D0* pDesc, const SharedRef_0000000140614050* pNew, Context_1407FA3D0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, false))
        return false;
    return true;
}

// 0x00000001407FA3D0
bool sub_00000001407FA3D0(const SharedRef_0000000140614050* pNew, SharedRef_0000000140614050* pTarget, Context_1407FA3D0* pContext)
{
    Desc_1407FA3D0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    HeldRef_1407FA3D0 tOld;
    if (!pDesc->tOnChangedFrom.IsSet() && !pDesc->tOnChanged.IsSet())
    {
        sub_000000014061D0E0(pTarget, pNew->pShared);
        return true;
    }
    sub_000000014061D0E0(&tOld, pTarget->pShared);
    sub_000000014061D0E0(pTarget, pNew->pShared);
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const SharedRef_0000000140614050*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    sub_000000014061D0E0(pTarget, tOld.pShared);
    return false;
}
