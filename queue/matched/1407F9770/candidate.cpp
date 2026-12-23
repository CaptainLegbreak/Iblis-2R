// 0x00000001407F9770: sets an array setting of four unsigned values an entry: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EEC00;
bool sub_00000001407EEC00(Array_1407EEC00* pThis, unsigned int nCapacity);   // 0x00000001407EEC00
Array_1407EEC00* sub_00000001407EDB40(Array_1407EEC00* pThis, const Array_1407EEC00* pOther);   // 0x00000001407EDB40


struct Entry_1407EDB40
{
    unsigned char aBytes[16];
};

struct Array_1407EEC00
{
    Entry_1407EDB40* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EEC00() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EEC00()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407EDB40, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EEC00& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDB40* pSource = tOther.pData;
            Entry_1407EDB40* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEC00(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDB40));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EEC00& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDB40* pSource = tOther.pData;
            Entry_1407EDB40* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEC00(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDB40));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F9770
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

// Tests a point against a box's optional lower (flag 1) and upper (flag 2) bounds, component by component as
// unsigned values, through all-ones masks; true when no component is out of range.
struct UInt4_1407FB100
{
    unsigned int a[4];
};

struct Mask4_1407FB100
{
    unsigned int a[4];

    __forceinline Mask4_1407FB100(const UInt4_1407FB100& l, const UInt4_1407FB100& r)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = l.a[i] < r.a[i] ? 0xFFFFFFFFu : 0u;
    }

    bool Any() const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct Bounds_1407FB100
{
    unsigned int nFlags;                        // 0x00
    char aUnk04[0x68 - 0x04];
    UInt4_1407FB100 vMin;                       // 0x68
    UInt4_1407FB100 vMax;                       // 0x78
};

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x00000001407FB100
static __declspec(noinline) bool sub_00000001407FB100(const UInt4_1407FB100* pPoint, const Bounds_1407FB100* pBounds)
{
    unsigned int nFlags = pBounds->nFlags;
    if ((nFlags & 1) && Mask4_1407FB100(*pPoint, pBounds->vMin).Any())
        return false;
    if ((nFlags & 2) && Mask4_1407FB100(pBounds->vMax, *pPoint).Any())
        return false;
    return true;
}

struct Desc_1407F9770
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F9770<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F9770<bool (*)(void*, const Array_1407EEC00*)> tOnChangedFrom;        // 0x18
    Callback_1407F9770<bool (*)(void*, const Array_1407EEC00*, bool)> tValidate;       // 0x28
};

struct Context_1407F9770
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F9770* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F9770* pDesc, const Array_1407EEC00* pNew, Context_1407F9770* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FB100(reinterpret_cast<const UInt4_1407FB100*>(&pNew->pData[i]), reinterpret_cast<const Bounds_1407FB100*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F9770
bool sub_00000001407F9770(const Array_1407EEC00* pNew, Array_1407EEC00* pTarget, Context_1407F9770* pContext)
{
    Desc_1407F9770* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EEC00 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407EDB40(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EEC00*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
