// 0x00000001407F9D90: sets an array setting of three floats an entry: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Buffer_1407EDAC0;
bool sub_00000001407EEB60(Buffer_1407EDAC0* pThis, unsigned int nCapacity);   // 0x00000001407EEB60
Buffer_1407EDAC0* sub_00000001407EDAC0(Buffer_1407EDAC0* pThis, const Buffer_1407EDAC0* pOther);   // 0x00000001407EDAC0


struct Entry_1407EDAC0
{
    unsigned char aBytes[12];
};

struct Buffer_1407EDAC0
{
    Entry_1407EDAC0* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Buffer_1407EDAC0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Buffer_1407EDAC0()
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
    __forceinline void Assign(const Buffer_1407EDAC0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDAC0* pSource = tOther.pData;
            Entry_1407EDAC0* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDAC0));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Buffer_1407EDAC0& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDAC0* pSource = tOther.pData;
            Entry_1407EDAC0* pDest = pData;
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
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDAC0));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F9D90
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
struct Vector3_1407FB2C0
{
    float x;
    float y;
    float z;
};

struct Mask3_1407FB2C0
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
inline Mask3_1407FB2C0 NotAtLeast(const Vector3_1407FB2C0& a, const Vector3_1407FB2C0& b)
{
    Mask3_1407FB2C0 tMask;
    tMask.aLanes[0] = (a.x >= b.x) - 1;
    tMask.aLanes[1] = (a.y >= b.y) - 1;
    tMask.aLanes[2] = (a.z >= b.z) - 1;
    return tMask;
}

struct Bounds_1407FB2C0
{
    unsigned int nFlags;                // 0x00: 1 minimum, 2 maximum
    char _unk0x04[0x64];
    Vector3_1407FB2C0 tMin;             // 0x68
    Vector3_1407FB2C0 tMax;             // 0x74
};

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x00000001407FB2C0
static __declspec(noinline) bool sub_00000001407FB2C0(const Vector3_1407FB2C0* pPoint, const Bounds_1407FB2C0* pBounds)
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

struct Desc_1407F9D90
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F9D90<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F9D90<bool (*)(void*, const Buffer_1407EDAC0*)> tOnChangedFrom;        // 0x18
    Callback_1407F9D90<bool (*)(void*, const Buffer_1407EDAC0*, bool)> tValidate;       // 0x28
};

struct Context_1407F9D90
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F9D90* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F9D90* pDesc, const Buffer_1407EDAC0* pNew, Context_1407F9D90* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FB2C0(reinterpret_cast<const Vector3_1407FB2C0*>(&pNew->pData[i]), reinterpret_cast<const Bounds_1407FB2C0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F9D90
bool sub_00000001407F9D90(const Buffer_1407EDAC0* pNew, Buffer_1407EDAC0* pTarget, Context_1407F9D90* pContext)
{
    Desc_1407F9D90* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Buffer_1407EDAC0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407EDAC0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Buffer_1407EDAC0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
