// 0x00000001407FA520: sets a setting that is a small array of references (four fit inside it). The old value is kept while
// the change callbacks run, and put back when one refuses.
struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
struct Array_00000001407FD010;
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the verified callers 0x1407FD010 and 0x1415BA540 pass the same array type to it

struct Slot_1407EE3F0;
struct Span_1407EE3F0
{
    Slot_1407EE3F0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

// A growable array that keeps its first 4 elements inside itself.
struct SmallArray_1407EE740
{
    struct Element
    {
        unsigned char aData[0x10];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[4 * sizeof(Element) + 7];
    };

    SmallArray_1407EE740() : nCountAndFlag(0) {}
    ~SmallArray_1407EE740()
    {
        if (Data())
        {
            unsigned int nCount = nCountAndFlag & 0x7FFFFFFF;
            sub_00000001407EE620((Slot_1407EE620*)Data(), 0, nCount);
        }
        sub_00000001407ECC80((Array_00000001407FD010*)this);
    }
    Slot_1407EE3F0* Data() const
    {
        if ((int)nCountAndFlag < 0)
            return (Slot_1407EE3F0*)tHeap.pElements;
        return (Slot_1407EE3F0*)(((unsigned long long)this + 0xF) & ~7ull);
    }
    void Assign(const Span_1407EE3F0* pOther);   // 0x00000001407EE3F0
    __forceinline void Assign(const SmallArray_1407EE740& tOther)
    {
        if (&tOther != this)
        {
            unsigned int nCount = tOther.nCountAndFlag & 0x7FFFFFFF;
            Span_1407EE3F0 tSpan;
            tSpan.pData = tOther.Data();
            tSpan.nCount = nCount;
            Assign(&tSpan);
        }
    }
};

template <typename F>
struct Callback_1407FA520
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

struct Desc_1407FA520
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_1407FA520<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_1407FA520<bool (*)(void*, const SmallArray_1407EE740*)> tOnChangedFrom;       // 0x18
    Callback_1407FA520<bool (*)(void*, const SmallArray_1407EE740*, bool)> tValidate;      // 0x28
};

struct Context_1407FA520
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407FA520* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407FA520* pDesc, const SmallArray_1407EE740* pNew, Context_1407FA520* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, false))
        return false;
    return true;
}

// 0x00000001407FA520
bool sub_00000001407FA520(const SmallArray_1407EE740* pNew, SmallArray_1407EE740* pTarget, Context_1407FA520* pContext)
{
    Desc_1407FA520* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    SmallArray_1407EE740 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.Assign(*pTarget);
    pTarget->Assign(*pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const SmallArray_1407EE740*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
