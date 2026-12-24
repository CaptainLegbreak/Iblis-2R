// 0x0000000140789400: sets a setting that is a small array of references (four fit inside it). The old value is kept while
// the change callbacks run, and put back when one refuses.
struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
struct Array_000000014078BEF0;
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the verified callers 0x14078BEF0 and 0x14152BDA0 pass the same array type to it

struct Slot_14077D2D0;
struct Span_14077D2D0
{
    Slot_14077D2D0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

// A growable array that keeps its first 4 elements inside itself.
struct SmallArray_14077D620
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

    SmallArray_14077D620() : nCountAndFlag(0) {}
    ~SmallArray_14077D620()
    {
        if (Data())
        {
            unsigned int nCount = nCountAndFlag & 0x7FFFFFFF;
            sub_000000014077D500((Slot_14077D500*)Data(), 0, nCount);
        }
        sub_000000014077BB60((Array_000000014078BEF0*)this);
    }
    Slot_14077D2D0* Data() const
    {
        if ((int)nCountAndFlag < 0)
            return (Slot_14077D2D0*)tHeap.pElements;
        return (Slot_14077D2D0*)(((unsigned long long)this + 0xF) & ~7ull);
    }
    void Assign(const Span_14077D2D0* pOther);   // 0x000000014077D2D0
    __forceinline void Assign(const SmallArray_14077D620& tOther)
    {
        if (&tOther != this)
        {
            unsigned int nCount = tOther.nCountAndFlag & 0x7FFFFFFF;
            Span_14077D2D0 tSpan;
            tSpan.pData = tOther.Data();
            tSpan.nCount = nCount;
            Assign(&tSpan);
        }
    }
};

template <typename F>
struct Callback_140789400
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

struct Desc_140789400
{
    unsigned int nFlags;                                                                 // 0x00
    Callback_140789400<bool (*)(void*)> tOnChanged;                                      // 0x08
    Callback_140789400<bool (*)(void*, const SmallArray_14077D620*)> tOnChangedFrom;       // 0x18
    Callback_140789400<bool (*)(void*, const SmallArray_14077D620*, bool)> tValidate;      // 0x28
};

struct Context_140789400
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140789400* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140789400* pDesc, const SmallArray_14077D620* pNew, Context_140789400* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, false))
        return false;
    return true;
}

// 0x0000000140789400
bool sub_0000000140789400(const SmallArray_14077D620* pNew, SmallArray_14077D620* pTarget, Context_140789400* pContext)
{
    Desc_140789400* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    SmallArray_14077D620 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.Assign(*pTarget);
    pTarget->Assign(*pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const SmallArray_14077D620*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
