// 0x0000000140788240: sets an array-of-sizes setting: every entry must pass the enabled size limits and the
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
struct Callback_140788240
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

// A two-component unsigned vector whose comparisons give a mask per component.
struct Mask2_140789E60
{
    int a[2];

    __forceinline Mask2_140789E60(int x, int y)
    {
        a[0] = x;
        a[1] = y;
    }

    __forceinline bool Any() const
    {
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct UVec2_140789E60
{
    unsigned int a[2];
};

static __forceinline Mask2_140789E60 operator<(const UVec2_140789E60& l, const UVec2_140789E60& r)
{
    return Mask2_140789E60(-(int)(l.a[0] < r.a[0]), -(int)(l.a[1] < r.a[1]));
}

struct Limits_140789E60
{
    unsigned int nFlags;                    // 0x00: 1 = check the minimum, 2 = check the maximum
    char pad04[0x64];
    UVec2_140789E60 tMin;                   // 0x68
    UVec2_140789E60 tMax;                   // 0x70
};

// True when the size is within the limits that are enabled. Defined here with internal linkage, as LTCG knew it
// leaves r8-r11 alone.
// 0x0000000140789E60
static __declspec(noinline) bool sub_0000000140789E60(const UVec2_140789E60* pSize, const Limits_140789E60* pLimits)
{
    const unsigned int nFlags = pLimits->nFlags;
    if ((nFlags & 1) && (*pSize < pLimits->tMin).Any())
        return false;
    if ((nFlags & 2) && (pLimits->tMax < *pSize).Any())
        return false;
    return true;
}


struct Desc_140788240
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788240<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788240<bool (*)(void*, const Array_140779330*)> tOnChangedFrom;        // 0x18
    Callback_140788240<bool (*)(void*, const Array_140779330*, bool)> tValidate;       // 0x28
};

struct Context_140788240
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788240* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788240* pDesc, const Array_140779330* pNew, Context_140788240* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789E60(reinterpret_cast<const UVec2_140789E60*>(&pNew->pData[i]), reinterpret_cast<const Limits_140789E60*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140788240
bool sub_0000000140788240(const Array_140779330* pNew, Array_140779330* pTarget, Context_140788240* pContext)
{
    Desc_140788240* pDesc = pContext->pDesc;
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
