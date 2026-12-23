// 0x00000001407F9B90: sets an array-of-points setting: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EA450;
bool sub_00000001407EA450(Array_1407EA450* pThis, unsigned int nCapacity);   // 0x00000001407EA450
Array_1407EA450* sub_00000001407EDA40(Array_1407EA450* pThis, const Array_1407EA450* pOther);   // 0x00000001407EDA40


struct Array_1407EA450
{
    unsigned long long* pData;              // 0x00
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
            const unsigned long long* pSource = tOther.pData;
            unsigned long long* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned long long));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EA450& tOther)
    {
        if (&tOther != this)
        {
            const unsigned long long* pSource = tOther.pData;
            unsigned long long* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned long long));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F9B90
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

struct Vec2_1407FB1F0 {
    float x;   // 0x00
    float y;   // 0x04
};

struct Mask2_1407FB1F0 {
    int n[2];
    Mask2_1407FB1F0(int a, int b) { n[0] = a; n[1] = b; }
};

struct Limits_1407FB1F0 {
    unsigned int nFlags;            // 0x00 (1: check the minimum, 2: check the maximum)
    unsigned char pad04[0x64];
    Vec2_1407FB1F0 vMin;            // 0x68
    Vec2_1407FB1F0 vMax;            // 0x70
};

// Per component: 0 where a is at least b, -1 elsewhere.
inline Mask2_1407FB1F0 Less_1407FB1F0(const Vec2_1407FB1F0& a, const Vec2_1407FB1F0& b)
{
    return Mask2_1407FB1F0((a.x >= b.x) - 1, (a.y >= b.y) - 1);
}

inline bool None_1407FB1F0(const Mask2_1407FB1F0& tMask)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (tMask.n[i] != 0)
            return false;
    }
    return true;
}

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone. Whether the point lies within the enabled limits (flag 1: not below the minimum, flag 2: not above the maximum).
// 0x00000001407FB1F0
static __declspec(noinline) bool sub_00000001407FB1F0(const Vec2_1407FB1F0* pPoint, const Limits_1407FB1F0* pLimits)
{
    if ((pLimits->nFlags & 1) && !None_1407FB1F0(Less_1407FB1F0(*pPoint, pLimits->vMin)))
        return false;
    if ((pLimits->nFlags & 2) && !None_1407FB1F0(Less_1407FB1F0(pLimits->vMax, *pPoint)))
        return false;
    return true;
}


struct Desc_1407F9B90
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F9B90<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F9B90<bool (*)(void*, const Array_1407EA450*)> tOnChangedFrom;        // 0x18
    Callback_1407F9B90<bool (*)(void*, const Array_1407EA450*, bool)> tValidate;       // 0x28
};

struct Context_1407F9B90
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F9B90* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F9B90* pDesc, const Array_1407EA450* pNew, Context_1407F9B90* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FB1F0(reinterpret_cast<const Vec2_1407FB1F0*>(&pNew->pData[i]), reinterpret_cast<const Limits_1407FB1F0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F9B90
bool sub_00000001407F9B90(const Array_1407EA450* pNew, Array_1407EA450* pTarget, Context_1407F9B90* pContext)
{
    Desc_1407F9B90* pDesc = pContext->pDesc;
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
