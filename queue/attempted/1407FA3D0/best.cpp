// Sets a shared-reference property through its descriptor's delegates: the validator may refuse the new value; when
// change listeners are set, the old value is kept, the new one stored, and either listener refusing puts the old
// value back. Returns whether the value was stored.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

struct HeldRef_1407FA3D0
{
    Shared_0000000140614050* pShared;

    HeldRef_1407FA3D0() : pShared(nullptr) {}
    ~HeldRef_1407FA3D0()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

template <class TFunction>
struct Delegate_1407FA3D0
{
    long long nOffset;
    TFunction pfn;

    bool IsSet() const { return nOffset || pfn; }
};

class Generic_1407FA3D0
{
};
typedef bool (Generic_1407FA3D0::*Validate_1407FA3D0)(const SharedRef_0000000140614050* pValue, void* pUnused);
typedef bool (Generic_1407FA3D0::*Changing_1407FA3D0)(SharedRef_0000000140614050* pOld);
typedef bool (Generic_1407FA3D0::*Changed_1407FA3D0)();

struct Descriptor_1407FA3D0
{
    void* p00;
    Delegate_1407FA3D0<Changed_1407FA3D0> tChanged;     // 0x08
    Delegate_1407FA3D0<Changing_1407FA3D0> tChanging;   // 0x18
    Delegate_1407FA3D0<Validate_1407FA3D0> tValidate;   // 0x28
};

struct Context_1407FA3D0
{
    char* pOwner;                                       // 0x00
    void* p08;
    Descriptor_1407FA3D0* pDescriptor;                  // 0x10
};

// 0x00000001407FA3D0
bool sub_00000001407FA3D0(const SharedRef_0000000140614050* pValue, SharedRef_0000000140614050* pField, const Context_1407FA3D0* pContext)
{
    Descriptor_1407FA3D0* pDescriptor = pContext->pDescriptor;
    Delegate_1407FA3D0<Validate_1407FA3D0> tValidate = pDescriptor->tValidate;
    if (tValidate.IsSet() && !(((Generic_1407FA3D0*)(pContext->pOwner + tValidate.nOffset))->*tValidate.pfn)(pValue, nullptr))
        return false;

    HeldRef_1407FA3D0 tOld;
    bool bResult;
    if (!pDescriptor->tChanging.IsSet() && !pDescriptor->tChanged.IsSet())
    {
        sub_000000014061D0E0(pField, pValue->pShared);
        bResult = true;
    }
    else
    {
        sub_000000014061D0E0((SharedRef_0000000140614050*)&tOld, pField->pShared);
        sub_000000014061D0E0(pField, pValue->pShared);
        if ((!pDescriptor->tChanging.IsSet() || (((Generic_1407FA3D0*)(pContext->pOwner + pDescriptor->tChanging.nOffset))->*pDescriptor->tChanging.pfn)((SharedRef_0000000140614050*)&tOld))
            && (!pDescriptor->tChanged.IsSet() || (((Generic_1407FA3D0*)(pContext->pOwner + pDescriptor->tChanged.nOffset))->*pDescriptor->tChanged.pfn)()))
        {
            bResult = true;
        }
        else
        {
            sub_000000014061D0E0(pField, tOld.pShared);
            bResult = false;
        }
    }
    return bResult;
}
