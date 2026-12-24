// 0x0000000140787A30: sets an array-of-vectors setting: every entry must be within the enabled limits and the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Int2_140789B80
{
    int x;
    int y;
};
struct Mask2_140789B80
{
    int aLane[2];

    Mask2_140789B80(int nX, int nY)
    {
        aLane[0] = nX;
        aLane[1] = nY;
    }
};
struct Bounds_140789B80
{
    unsigned char nFlags;                   // 0x00, 1: has a minimum, 2: has a maximum
    char unk0x01[0x67];
    Int2_140789B80 tMin;                    // 0x68
    Int2_140789B80 tMax;                    // 0x70
};

inline Mask2_140789B80 LessThan_140789B80(const Int2_140789B80& tA, const Int2_140789B80& tB)
{
    return Mask2_140789B80(tA.x < tB.x ? -1 : 0, tA.y < tB.y ? -1 : 0);
}

inline Mask2_140789B80 GreaterThan_140789B80(const Int2_140789B80& tA, const Int2_140789B80& tB)
{
    return Mask2_140789B80(tA.x > tB.x ? -1 : 0, tA.y > tB.y ? -1 : 0);
}

inline bool Any_140789B80(const Mask2_140789B80& tMask)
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
// 0x0000000140789B80
static __declspec(noinline) bool sub_0000000140789B80(const Int2_140789B80* pPoint, const Bounds_140789B80* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Mask2_140789B80 tBelow = LessThan_140789B80(*pPoint, pBounds->tMin);
        if (Any_140789B80(tBelow))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Mask2_140789B80 tAbove = GreaterThan_140789B80(*pPoint, pBounds->tMax);
        if (Any_140789B80(tAbove))
            return false;
    }
    return true;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_140779330;
bool sub_0000000140779330(Array_140779330* pThis, unsigned int nCapacity);   // 0x0000000140779330
Array_140779330* sub_000000014077C920(Array_140779330* pThis, const Array_140779330* pOther);   // 0x000000014077C920

struct Array_140779330
{
    Int2_140789B80* pData;              // 0x00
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
            const Int2_140789B80* pSource = tOther.pData;
            Int2_140789B80* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int2_140789B80));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_140779330& tOther)
    {
        if (&tOther != this)
        {
            const Int2_140789B80* pSource = tOther.pData;
            Int2_140789B80* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Int2_140789B80));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140787A30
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

struct Desc_140787A30
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140787A30<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140787A30<bool (*)(void*, const Array_140779330*)> tOnChangedFrom;        // 0x18
    Callback_140787A30<bool (*)(void*, const Array_140779330*, bool)> tValidate;       // 0x28
};

struct Context_140787A30
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140787A30* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140787A30* pDesc, const Array_140779330* pNew, Context_140787A30* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_0000000140789B80(&pNew->pData[i], reinterpret_cast<const Bounds_140789B80*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140787A30
bool sub_0000000140787A30(const Array_140779330* pNew, Array_140779330* pTarget, Context_140787A30* pContext)
{
    Desc_140787A30* pDesc = pContext->pDesc;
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
