// 0x0000000140788440: sets an array setting of three unsigned values an entry: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Buffer_14077C9A0;
bool sub_000000014077DA40(Buffer_14077C9A0* pThis, unsigned int nCapacity);   // 0x000000014077DA40
Buffer_14077C9A0* sub_000000014077C9A0(Buffer_14077C9A0* pThis, const Buffer_14077C9A0* pOther);   // 0x000000014077C9A0


struct Entry_14077C9A0
{
    unsigned char aBytes[12];
};

struct Buffer_14077C9A0
{
    Entry_14077C9A0* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Buffer_14077C9A0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Buffer_14077C9A0()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077C9A0, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Buffer_14077C9A0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_14077C9A0* pSource = tOther.pData;
            Entry_14077C9A0* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077DA40(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_14077C9A0));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Buffer_14077C9A0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_14077C9A0* pSource = tOther.pData;
            Entry_14077C9A0* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077DA40(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_14077C9A0));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140788440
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

// A per-component comparison result: -1 where the comparison holds, else 0.
struct Mask3_140789F10
{
    int a[3];

    bool Any() const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct UVec3_140789F10
{
    unsigned int v[3];
};

inline Mask3_140789F10 LessThan(const UVec3_140789F10& tLeft, const UVec3_140789F10& tRight)
{
    Mask3_140789F10 tMask;
    tMask.a[0] = tLeft.v[0] < tRight.v[0] ? -1 : 0;
    tMask.a[1] = tLeft.v[1] < tRight.v[1] ? -1 : 0;
    tMask.a[2] = tLeft.v[2] < tRight.v[2] ? -1 : 0;
    return tMask;
}

// Optional lower and upper limits, each switched on by a flag bit.
struct Limits_140789F10
{
    unsigned int nFlags;                    // 0x00: bit 0 minimum, bit 1 maximum
    char pad04[0x64];
    UVec3_140789F10 tMin;                   // 0x68
    UVec3_140789F10 tMax;                   // 0x74
};

// True when the point is inside every limit that is switched on.
// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x0000000140789F10
static __declspec(noinline) bool sub_0000000140789F10(const UVec3_140789F10* pPoint, const Limits_140789F10* pLimits)
{
    if ((pLimits->nFlags & 1) && LessThan(*pPoint, pLimits->tMin).Any())
        return false;
    if ((pLimits->nFlags & 2) && LessThan(pLimits->tMax, *pPoint).Any())
        return false;
    return true;
}

struct Desc_140788440
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788440<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788440<bool (*)(void*, const Buffer_14077C9A0*)> tOnChangedFrom;        // 0x18
    Callback_140788440<bool (*)(void*, const Buffer_14077C9A0*, bool)> tValidate;       // 0x28
};

struct Context_140788440
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788440* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788440* pDesc, const Buffer_14077C9A0* pNew, Context_140788440* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789F10(reinterpret_cast<const UVec3_140789F10*>(&pNew->pData[i]), reinterpret_cast<const Limits_140789F10*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140788440
bool sub_0000000140788440(const Buffer_14077C9A0* pNew, Buffer_14077C9A0* pTarget, Context_140788440* pContext)
{
    Desc_140788440* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Buffer_14077C9A0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C9A0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Buffer_14077C9A0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
