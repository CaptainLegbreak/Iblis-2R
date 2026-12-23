// 0x00000001407F8B50: sets an array-of-vectors setting: every entry must be within the enabled limits and the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Int2_1407FACA0
{
    int x;
    int y;
};
struct Mask2_1407FACA0
{
    int aLane[2];

    Mask2_1407FACA0(int nX, int nY)
    {
        aLane[0] = nX;
        aLane[1] = nY;
    }
};
struct Bounds_1407FACA0
{
    unsigned char nFlags;                   // 0x00, 1: has a minimum, 2: has a maximum
    char unk0x01[0x67];
    Int2_1407FACA0 tMin;                    // 0x68
    Int2_1407FACA0 tMax;                    // 0x70
};

inline Mask2_1407FACA0 LessThan_1407FACA0(const Int2_1407FACA0& tA, const Int2_1407FACA0& tB)
{
    return Mask2_1407FACA0(tA.x < tB.x ? -1 : 0, tA.y < tB.y ? -1 : 0);
}

inline Mask2_1407FACA0 GreaterThan_1407FACA0(const Int2_1407FACA0& tA, const Int2_1407FACA0& tB)
{
    return Mask2_1407FACA0(tA.x > tB.x ? -1 : 0, tA.y > tB.y ? -1 : 0);
}

inline bool Any_1407FACA0(const Mask2_1407FACA0& tMask)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (tMask.aLane[i] != 0)
            return true;
    }
    return false;
}

// Whether the point lies inside the bounds: not below the minimum when one is set, not above the maximum when one
// is set.
// 0x00000001407FACA0
static __declspec(noinline) bool sub_00000001407FACA0(const Int2_1407FACA0* pPoint, const Bounds_1407FACA0* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Mask2_1407FACA0 tBelow = LessThan_1407FACA0(*pPoint, pBounds->tMin);
        if (Any_1407FACA0(tBelow))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Mask2_1407FACA0 tAbove = GreaterThan_1407FACA0(*pPoint, pBounds->tMax);
        if (Any_1407FACA0(tAbove))
            return false;
    }
    return true;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EA450;
bool sub_00000001407EA450(Array_1407EA450* pThis, unsigned int nCapacity);   // 0x00000001407EA450
Array_1407EA450* sub_00000001407EDA40(Array_1407EA450* pThis, const Array_1407EA450* pOther);   // 0x00000001407EDA40

struct Array_1407EA450
{
    Int2_1407FACA0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EA450() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EA450()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407EDA40, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EA450& tOther)
    {
        if (&tOther != this)
        {
            const Int2_1407FACA0* pSource = tOther.pData;
            Int2_1407FACA0* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EA450(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int2_1407FACA0));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EA450& tOther)
    {
        if (&tOther != this)
        {
            const Int2_1407FACA0* pSource = tOther.pData;
            Int2_1407FACA0* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EA450(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int2_1407FACA0));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F8B50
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

struct Desc_1407F8B50
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F8B50<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F8B50<bool (*)(void*, const Array_1407EA450*)> tOnChangedFrom;        // 0x18
    Callback_1407F8B50<bool (*)(void*, const Array_1407EA450*, bool)> tValidate;       // 0x28
};

struct Context_1407F8B50
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F8B50* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F8B50* pDesc, const Array_1407EA450* pNew, Context_1407F8B50* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FACA0(&pNew->pData[i], reinterpret_cast<const Bounds_1407FACA0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F8B50
bool sub_00000001407F8B50(const Array_1407EA450* pNew, Array_1407EA450* pTarget, Context_1407F8B50* pContext)
{
    Desc_1407F8B50* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EA450 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407EDA40(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EA450*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
