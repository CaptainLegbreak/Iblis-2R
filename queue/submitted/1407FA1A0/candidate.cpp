// 0x00000001407FA1A0: sets an array-of-references setting. The object is told of every reference that leaves the array and of
// every one that comes in; the old value is kept while the change callbacks run, and put back when one refuses.
struct RefCounted_1407E9A20;

struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20

struct RefView_1407EE500
{
    RefCounted_1407E9A20* const* pData;     // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_00000001407EE500(RefArray_1407E9A20* pArray, const RefView_1407EE500* pView);   // 0x00000001407EE500

struct RefArray_1407E9A20
{
    RefCounted_1407E9A20** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    RefArray_1407E9A20() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_1407E9A20() { sub_00000001407E9A20(this); }
    __forceinline RefView_1407EE500 View() const
    {
        RefView_1407EE500 tView = { pData, nCount };
        return tView;
    }
    __forceinline void Assign(const RefArray_1407E9A20& tOther)
    {
        if (&tOther != this)
        {
            RefView_1407EE500 tView = { tOther.pData, tOther.nCount };
            sub_00000001407EE500(this, &tView);
        }
    }
};

// Tell the object that it no longer refers to an item, or that it now does.
void sub_00000001407F6340(char* pObject, RefCounted_1407E9A20** ppItem);   // 0x00000001407F6340
void sub_00000001407F61D0(char* pObject, RefCounted_1407E9A20** ppItem);   // 0x00000001407F61D0

__forceinline void Detach_1407FA1A0(char* const& rObject, const RefArray_1407E9A20& tItems)
{
    const RefView_1407EE500 tView = tItems.View();
    RefCounted_1407E9A20** pItem = const_cast<RefCounted_1407E9A20**>(tView.pData);
    char* const pObject = rObject;
    for (unsigned int i = 0; i < tView.nCount; ++i, ++pItem)
    {
        if (*pItem)
            sub_00000001407F6340(pObject, pItem);
    }
}
__forceinline void Attach_1407FA1A0(char* const& rObject, const RefArray_1407E9A20& tItems)
{
    const RefView_1407EE500 tView = tItems.View();
    RefCounted_1407E9A20** pItem = const_cast<RefCounted_1407E9A20**>(tView.pData);
    char* const pObject = rObject;
    for (unsigned int i = 0; i < tView.nCount; ++i, ++pItem)
        sub_00000001407F61D0(pObject, pItem);
}

template <typename F>
struct Callback_1407FA1A0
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

struct Desc_1407FA1A0
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_1407FA1A0<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_1407FA1A0<bool (*)(void*, const RefArray_1407E9A20*)> tOnChangedFrom;       // 0x18
    Callback_1407FA1A0<bool (*)(void*, const RefArray_1407E9A20*, bool)> tValidate;      // 0x28
};

struct Context_1407FA1A0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407FA1A0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407FA1A0* pDesc, const RefArray_1407E9A20* pNew, Context_1407FA1A0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407FA1A0
bool sub_00000001407FA1A0(const RefArray_1407E9A20* pNew, RefArray_1407E9A20* pTarget, Context_1407FA1A0* pContext)
{
    Desc_1407FA1A0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    RefArray_1407E9A20 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.Assign(*pTarget);
    Detach_1407FA1A0(pContext->pObject, *pTarget);
    pTarget->Assign(*pNew);
    Attach_1407FA1A0(pContext->pObject, *pTarget);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const RefArray_1407E9A20*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    Detach_1407FA1A0(pContext->pObject, *pTarget);
    pTarget->Assign(tOld);
    Attach_1407FA1A0(pContext->pObject, *pTarget);
    return false;
}
