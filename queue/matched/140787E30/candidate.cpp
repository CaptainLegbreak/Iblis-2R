// 0x0000000140787E30: sets an array-of-vectors setting: every entry must be within the enabled limits and the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

// Returns whether an 4-component integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int4_140789D40
{
    int a[4];
};

struct Bounds_140789D40
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int4_140789D40 tMin;                    // 0x68
    Int4_140789D40 tMax;                    // 0x78
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int4_140789D40 AtLeast_140789D40(const Int4_140789D40& p, const Int4_140789D40& q)
{
    Int4_140789D40 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    r.a[3] = (p.a[3] >= q.a[3]) - 1;
    return r;
}

inline Int4_140789D40 AtMost_140789D40(const Int4_140789D40& p, const Int4_140789D40& q)
{
    Int4_140789D40 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    r.a[3] = (p.a[3] <= q.a[3]) - 1;
    return r;
}

inline bool AllZero_140789D40(const Int4_140789D40& r)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x0000000140789D40
static __declspec(noinline) bool sub_0000000140789D40(const Int4_140789D40* pPoint, const Bounds_140789D40* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int4_140789D40 r = AtLeast_140789D40(*pPoint, pBounds->tMin);
        if (!AllZero_140789D40(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int4_140789D40 r = AtMost_140789D40(*pPoint, pBounds->tMax);
        if (!AllZero_140789D40(r))
            return false;
    }
    return true;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_14077DAE0;
bool sub_000000014077DAE0(Array_14077DAE0* pThis, unsigned int nCapacity);   // 0x000000014077DAE0
Array_14077DAE0* sub_000000014077CA20(Array_14077DAE0* pThis, const Array_14077DAE0* pOther);   // 0x000000014077CA20

struct Array_14077DAE0
{
    Int4_140789D40* pData;              // 0x00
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
            const Int4_140789D40* pSource = tOther.pData;
            Int4_140789D40* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int4_140789D40));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_14077DAE0& tOther)
    {
        if (&tOther != this)
        {
            const Int4_140789D40* pSource = tOther.pData;
            Int4_140789D40* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int4_140789D40));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140787E30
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

struct Desc_140787E30
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140787E30<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140787E30<bool (*)(void*, const Array_14077DAE0*)> tOnChangedFrom;        // 0x18
    Callback_140787E30<bool (*)(void*, const Array_14077DAE0*, bool)> tValidate;       // 0x28
};

struct Context_140787E30
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140787E30* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140787E30* pDesc, const Array_14077DAE0* pNew, Context_140787E30* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789D40(&pNew->pData[i], reinterpret_cast<const Bounds_140789D40*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140787E30
bool sub_0000000140787E30(const Array_14077DAE0* pNew, Array_14077DAE0* pTarget, Context_140787E30* pContext)
{
    Desc_140787E30* pDesc = pContext->pDesc;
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
