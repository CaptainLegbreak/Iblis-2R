// 0x0000000140788650: sets an array setting of four unsigned values an entry: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_14077DAE0;
bool sub_000000014077DAE0(Array_14077DAE0* pThis, unsigned int nCapacity);   // 0x000000014077DAE0
Array_14077DAE0* sub_000000014077CA20(Array_14077DAE0* pThis, const Array_14077DAE0* pOther);   // 0x000000014077CA20


struct Entry_14077CA20
{
    unsigned char aBytes[16];
};

struct Array_14077DAE0
{
    Entry_14077CA20* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_14077DAE0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_14077DAE0()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077CA20, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_14077DAE0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_14077CA20* pSource = tOther.pData;
            Entry_14077CA20* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077DAE0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_14077CA20));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_14077DAE0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_14077CA20* pSource = tOther.pData;
            Entry_14077CA20* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077DAE0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_14077CA20));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140788650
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
struct UInt4_140789FE0
{
    unsigned int a[4];
};

struct Mask4_140789FE0
{
    unsigned int a[4];

    __forceinline Mask4_140789FE0(const UInt4_140789FE0& l, const UInt4_140789FE0& r)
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

struct Bounds_140789FE0
{
    unsigned int nFlags;                        // 0x00
    char aUnk04[0x68 - 0x04];
    UInt4_140789FE0 vMin;                       // 0x68
    UInt4_140789FE0 vMax;                       // 0x78
};

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x0000000140789FE0
static __declspec(noinline) bool sub_0000000140789FE0(const UInt4_140789FE0* pPoint, const Bounds_140789FE0* pBounds)
{
    unsigned int nFlags = pBounds->nFlags;
    if ((nFlags & 1) && Mask4_140789FE0(*pPoint, pBounds->vMin).Any())
        return false;
    if ((nFlags & 2) && Mask4_140789FE0(pBounds->vMax, *pPoint).Any())
        return false;
    return true;
}

struct Desc_140788650
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788650<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788650<bool (*)(void*, const Array_14077DAE0*)> tOnChangedFrom;        // 0x18
    Callback_140788650<bool (*)(void*, const Array_14077DAE0*, bool)> tValidate;       // 0x28
};

struct Context_140788650
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788650* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788650* pDesc, const Array_14077DAE0* pNew, Context_140788650* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789FE0(reinterpret_cast<const UInt4_140789FE0*>(&pNew->pData[i]), reinterpret_cast<const Bounds_140789FE0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140788650
bool sub_0000000140788650(const Array_14077DAE0* pNew, Array_14077DAE0* pTarget, Context_140788650* pContext)
{
    Desc_140788650* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_14077DAE0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077CA20(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_14077DAE0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
