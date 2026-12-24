// 0x0000000140789080: sets an array-of-references setting. The object is told of every reference that leaves the array and of
// every one that comes in; the old value is kept while the change callbacks run, and put back when one refuses.
struct RefCounted_140778900;

struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900

struct RefView_14077D3E0
{
    RefCounted_140778900* const* pData;     // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_000000014077D3E0(RefArray_140778900* pArray, const RefView_14077D3E0* pView);   // 0x000000014077D3E0

struct RefArray_140778900
{
    RefCounted_140778900** pData;           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    RefArray_140778900() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~RefArray_140778900() { sub_0000000140778900(this); }
    __forceinline RefView_14077D3E0 View() const
    {
        RefView_14077D3E0 tView = { pData, nCount };
        return tView;
    }
    __forceinline void Assign(const RefArray_140778900& tOther)
    {
        if (&tOther != this)
        {
            RefView_14077D3E0 tView = { tOther.pData, tOther.nCount };
            sub_000000014077D3E0(this, &tView);
        }
    }
};

// Tell the object that it no longer refers to an item, or that it now does.
void sub_0000000140785220(char* pObject, RefCounted_140778900** ppItem);   // 0x0000000140785220
void sub_00000001407850B0(char* pObject, RefCounted_140778900** ppItem);   // 0x00000001407850B0

__forceinline void Detach_140789080(char* const& rObject, const RefArray_140778900& tItems)
{
    const RefView_14077D3E0 tView = tItems.View();
    RefCounted_140778900** pItem = const_cast<RefCounted_140778900**>(tView.pData);
    char* const pObject = rObject;
    for (unsigned int i = 0; i < tView.nCount; ++i, ++pItem)
    {
        if (*pItem)
            sub_0000000140785220(pObject, pItem);
    }
}
__forceinline void Attach_140789080(char* const& rObject, const RefArray_140778900& tItems)
{
    const RefView_14077D3E0 tView = tItems.View();
    RefCounted_140778900** pItem = const_cast<RefCounted_140778900**>(tView.pData);
    char* const pObject = rObject;
    for (unsigned int i = 0; i < tView.nCount; ++i, ++pItem)
        sub_00000001407850B0(pObject, pItem);
}

template <typename F>
struct Callback_140789080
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

struct Desc_140789080
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_140789080<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_140789080<bool (*)(void*, const RefArray_140778900*)> tOnChangedFrom;       // 0x18
    Callback_140789080<bool (*)(void*, const RefArray_140778900*, bool)> tValidate;      // 0x28
};

struct Context_140789080
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140789080* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140789080* pDesc, const RefArray_140778900* pNew, Context_140789080* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140789080
bool sub_0000000140789080(const RefArray_140778900* pNew, RefArray_140778900* pTarget, Context_140789080* pContext)
{
    Desc_140789080* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    RefArray_140778900 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.Assign(*pTarget);
    Detach_140789080(pContext->pObject, *pTarget);
    pTarget->Assign(*pNew);
    Attach_140789080(pContext->pObject, *pTarget);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const RefArray_140778900*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    Detach_140789080(pContext->pObject, *pTarget);
    pTarget->Assign(tOld);
    Attach_140789080(pContext->pObject, *pTarget);
    return false;
}
