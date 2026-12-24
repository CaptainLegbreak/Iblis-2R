// 0x0000000140788A70: sets an array-of-points setting: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_140779330;
bool sub_0000000140779330(Array_140779330* pThis, unsigned int nCapacity);   // 0x0000000140779330
Array_140779330* sub_000000014077C920(Array_140779330* pThis, const Array_140779330* pOther);   // 0x000000014077C920


struct Array_140779330
{
    unsigned long long* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_140779330() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_140779330()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077C920, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_140779330& tOther)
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
                        if (!sub_0000000140779330(this, nOtherSize))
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
    __forceinline void CopyFrom(const Array_140779330& tOther)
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
                        if (!sub_0000000140779330(this, nOtherSize))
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
struct Callback_140788A70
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

struct Vec2_14078A0D0 {
    float x;   // 0x00
    float y;   // 0x04
};

struct Mask2_14078A0D0 {
    int n[2];
    Mask2_14078A0D0(int a, int b) { n[0] = a; n[1] = b; }
};

struct Limits_14078A0D0 {
    unsigned int nFlags;            // 0x00 (1: check the minimum, 2: check the maximum)
    unsigned char pad04[0x64];
    Vec2_14078A0D0 vMin;            // 0x68
    Vec2_14078A0D0 vMax;            // 0x70
};

// Per component: 0 where a is at least b, -1 elsewhere.
inline Mask2_14078A0D0 Less_14078A0D0(const Vec2_14078A0D0& a, const Vec2_14078A0D0& b)
{
    return Mask2_14078A0D0((a.x >= b.x) - 1, (a.y >= b.y) - 1);
}

inline bool None_14078A0D0(const Mask2_14078A0D0& tMask)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (tMask.n[i] != 0)
            return false;
    }
    return true;
}

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone. Whether the point lies within the enabled limits (flag 1: not below the minimum, flag 2: not above the maximum).
// 0x000000014078A0D0
static __declspec(noinline) bool sub_000000014078A0D0(const Vec2_14078A0D0* pPoint, const Limits_14078A0D0* pLimits)
{
    if ((pLimits->nFlags & 1) && !None_14078A0D0(Less_14078A0D0(*pPoint, pLimits->vMin)))
        return false;
    if ((pLimits->nFlags & 2) && !None_14078A0D0(Less_14078A0D0(pLimits->vMax, *pPoint)))
        return false;
    return true;
}


struct Desc_140788A70
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788A70<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788A70<bool (*)(void*, const Array_140779330*)> tOnChangedFrom;        // 0x18
    Callback_140788A70<bool (*)(void*, const Array_140779330*, bool)> tValidate;       // 0x28
};

struct Context_140788A70
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788A70* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788A70* pDesc, const Array_140779330* pNew, Context_140788A70* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_000000014078A0D0(reinterpret_cast<const Vec2_14078A0D0*>(&pNew->pData[i]), reinterpret_cast<const Limits_14078A0D0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140788A70
bool sub_0000000140788A70(const Array_140779330* pNew, Array_140779330* pTarget, Context_140788A70* pContext)
{
    Desc_140788A70* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_140779330 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C920(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_140779330*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
