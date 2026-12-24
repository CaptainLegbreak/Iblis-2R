// 0x0000000140787C30: sets an array-of-vectors setting: every entry must be within the enabled limits and the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

// Returns whether an integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int3_140789C50
{
    int a[3];
};

struct Bounds_140789C50
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int3_140789C50 tMin;                    // 0x68
    Int3_140789C50 tMax;                    // 0x74
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int3_140789C50 AtLeast_140789C50(const Int3_140789C50& p, const Int3_140789C50& q)
{
    Int3_140789C50 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    return r;
}

inline Int3_140789C50 AtMost_140789C50(const Int3_140789C50& p, const Int3_140789C50& q)
{
    Int3_140789C50 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    return r;
}

inline bool AllZero_140789C50(const Int3_140789C50& r)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x0000000140789C50
static __declspec(noinline) bool sub_0000000140789C50(const Int3_140789C50* pPoint, const Bounds_140789C50* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int3_140789C50 r = AtLeast_140789C50(*pPoint, pBounds->tMin);
        if (!AllZero_140789C50(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int3_140789C50 r = AtMost_140789C50(*pPoint, pBounds->tMax);
        if (!AllZero_140789C50(r))
            return false;
    }
    return true;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_14077DA40;
bool sub_000000014077DA40(Array_14077DA40* pThis, unsigned int nCapacity);   // 0x000000014077DA40
// iblis: differs this unit's own view of the types; same registers and sizes
Array_14077DA40* sub_000000014077C9A0(Array_14077DA40* pThis, const Array_14077DA40* pOther);   // 0x000000014077C9A0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_14077DA40
{
    Int3_140789C50* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_14077DA40() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_14077DA40()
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
    __forceinline void Assign(const Array_14077DA40& tOther)
    {
        if (&tOther != this)
        {
            const Int3_140789C50* pSource = tOther.pData;
            Int3_140789C50* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int3_140789C50));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_14077DA40& tOther)
    {
        if (&tOther != this)
        {
            const Int3_140789C50* pSource = tOther.pData;
            Int3_140789C50* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int3_140789C50));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140787C30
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

struct Desc_140787C30
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140787C30<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140787C30<bool (*)(void*, const Array_14077DA40*)> tOnChangedFrom;        // 0x18
    Callback_140787C30<bool (*)(void*, const Array_14077DA40*, bool)> tValidate;       // 0x28
};

struct Context_140787C30
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140787C30* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140787C30* pDesc, const Array_14077DA40* pNew, Context_140787C30* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789C50(&pNew->pData[i], reinterpret_cast<const Bounds_140789C50*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140787C30
bool sub_0000000140787C30(const Array_14077DA40* pNew, Array_14077DA40* pTarget, Context_140787C30* pContext)
{
    Desc_140787C30* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_14077DA40 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C9A0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_14077DA40*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
