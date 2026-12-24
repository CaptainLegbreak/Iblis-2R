// 0x0000000140788C70: sets an array setting of three floats an entry: every entry must pass the enabled size limits and the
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
struct Callback_140788C70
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

// Whether a point is inside a box's bounds: below no enabled minimum (flag 1) and above no enabled maximum (flag 2).
// Each test builds a three-lane mask (all bits set where the point is outside, NaN included) and fails if any lane
// is set.
struct Vector3_14078A1A0
{
    float x;
    float y;
    float z;
};

struct Mask3_14078A1A0
{
    int aLanes[3];

    bool Any() const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (aLanes[i] != 0)
                return true;
        }
        return false;
    }
};

// all bits set in each lane where a < b (or the two do not compare)
inline Mask3_14078A1A0 NotAtLeast(const Vector3_14078A1A0& a, const Vector3_14078A1A0& b)
{
    Mask3_14078A1A0 tMask;
    tMask.aLanes[0] = (a.x >= b.x) - 1;
    tMask.aLanes[1] = (a.y >= b.y) - 1;
    tMask.aLanes[2] = (a.z >= b.z) - 1;
    return tMask;
}

struct Bounds_14078A1A0
{
    unsigned int nFlags;                // 0x00: 1 minimum, 2 maximum
    char _unk0x04[0x64];
    Vector3_14078A1A0 tMin;             // 0x68
    Vector3_14078A1A0 tMax;             // 0x74
};

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x000000014078A1A0
static __declspec(noinline) bool sub_000000014078A1A0(const Vector3_14078A1A0* pPoint, const Bounds_14078A1A0* pBounds)
{
    unsigned int nFlags = pBounds->nFlags;
    if (nFlags & 1)
    {
        if (NotAtLeast(*pPoint, pBounds->tMin).Any())
            return false;
    }
    if (nFlags & 2)
    {
        if (NotAtLeast(pBounds->tMax, *pPoint).Any())
            return false;
    }
    return true;
}

struct Desc_140788C70
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788C70<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788C70<bool (*)(void*, const Buffer_14077C9A0*)> tOnChangedFrom;        // 0x18
    Callback_140788C70<bool (*)(void*, const Buffer_14077C9A0*, bool)> tValidate;       // 0x28
};

struct Context_140788C70
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788C70* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788C70* pDesc, const Buffer_14077C9A0* pNew, Context_140788C70* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_000000014078A1A0(reinterpret_cast<const Vector3_14078A1A0*>(&pNew->pData[i]), reinterpret_cast<const Bounds_14078A1A0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140788C70
bool sub_0000000140788C70(const Buffer_14077C9A0* pNew, Buffer_14077C9A0* pTarget, Context_140788C70* pContext)
{
    Desc_140788C70* pDesc = pContext->pDesc;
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
