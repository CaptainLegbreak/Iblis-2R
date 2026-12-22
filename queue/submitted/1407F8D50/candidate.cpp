// 0x00000001407F8D50: sets an array-of-vectors setting: every entry must be within the enabled limits and the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

// Returns whether an integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int3_1407FAD70
{
    int a[3];
};

struct Bounds_1407FAD70
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int3_1407FAD70 tMin;                    // 0x68
    Int3_1407FAD70 tMax;                    // 0x74
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int3_1407FAD70 AtLeast_1407FAD70(const Int3_1407FAD70& p, const Int3_1407FAD70& q)
{
    Int3_1407FAD70 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    return r;
}

inline Int3_1407FAD70 AtMost_1407FAD70(const Int3_1407FAD70& p, const Int3_1407FAD70& q)
{
    Int3_1407FAD70 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    return r;
}

inline bool AllZero_1407FAD70(const Int3_1407FAD70& r)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x00000001407FAD70
static __declspec(noinline) bool sub_00000001407FAD70(const Int3_1407FAD70* pPoint, const Bounds_1407FAD70* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int3_1407FAD70 r = AtLeast_1407FAD70(*pPoint, pBounds->tMin);
        if (!AllZero_1407FAD70(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int3_1407FAD70 r = AtMost_1407FAD70(*pPoint, pBounds->tMax);
        if (!AllZero_1407FAD70(r))
            return false;
    }
    return true;
}

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EEB60;
bool sub_00000001407EEB60(Array_1407EEB60* pThis, unsigned int nCapacity);   // 0x00000001407EEB60
// iblis: differs this unit's own view of the types; same registers and sizes
Array_1407EEB60* sub_00000001407EDAC0(Array_1407EEB60* pThis, const Array_1407EEB60* pOther);   // 0x00000001407EDAC0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_1407EEB60
{
    Int3_1407FAD70* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EEB60() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EEB60()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407EDAC0, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EEB60& tOther)
    {
        if (&tOther != this)
        {
            const Int3_1407FAD70* pSource = tOther.pData;
            Int3_1407FAD70* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEB60(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int3_1407FAD70));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EEB60& tOther)
    {
        if (&tOther != this)
        {
            const Int3_1407FAD70* pSource = tOther.pData;
            Int3_1407FAD70* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEB60(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int3_1407FAD70));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F8D50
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

struct Desc_1407F8D50
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F8D50<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F8D50<bool (*)(void*, const Array_1407EEB60*)> tOnChangedFrom;        // 0x18
    Callback_1407F8D50<bool (*)(void*, const Array_1407EEB60*, bool)> tValidate;       // 0x28
};

struct Context_1407F8D50
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F8D50* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F8D50* pDesc, const Array_1407EEB60* pNew, Context_1407F8D50* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FAD70(&pNew->pData[i], reinterpret_cast<const Bounds_1407FAD70*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F8D50
bool sub_00000001407F8D50(const Array_1407EEB60* pNew, Array_1407EEB60* pTarget, Context_1407F8D50* pContext)
{
    Desc_1407F8D50* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EEB60 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407EDAC0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EEB60*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
