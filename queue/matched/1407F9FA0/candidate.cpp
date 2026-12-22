// 0x00000001407F9FA0: sets an array setting of four floats an entry: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EEC00;
bool sub_00000001407EEC00(Array_1407EEC00* pThis, unsigned int nCapacity);   // 0x00000001407EEC00
Array_1407EEC00* sub_00000001407EDB40(Array_1407EEC00* pThis, const Array_1407EEC00* pOther);   // 0x00000001407EDB40


struct Entry_1407EDB40
{
    unsigned char aBytes[16];
};

struct Array_1407EEC00
{
    Entry_1407EDB40* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EEC00() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EEC00()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407EDB40, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EEC00& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDB40* pSource = tOther.pData;
            Entry_1407EDB40* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEC00(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDB40));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EEC00& tOther)
    {
        if (&tOther != this)
        {
            const Entry_1407EDB40* pSource = tOther.pData;
            Entry_1407EDB40* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEC00(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Entry_1407EDB40));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F9FA0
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

// True if the four values lie inside the limits that are set: at least the minimum (flag 1, at 0x68) and at most
// the maximum (flag 2, at 0x78), component by component.

struct Vector4_1407FB3C0
{
    float a[4];
};

struct Mask4_1407FB3C0
{
    int a[4];

    // -1 in each component where tLeft is less than tRight.
    Mask4_1407FB3C0(const Vector4_1407FB3C0& tLeft, const Vector4_1407FB3C0& tRight)
    {
        for (unsigned int i = 0; i < 4; ++i)
            a[i] = tLeft.a[i] >= tRight.a[i] ? 0 : -1;
    }

    bool IsZero() const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (a[i] != 0)
                return false;
        }
        return true;
    }
};

struct Limits_1407FB3C0
{
    unsigned int nFlags;                // 0x00
    char aUnknown04[0x68 - 0x04];
    Vector4_1407FB3C0 tMin;             // 0x68
    Vector4_1407FB3C0 tMax;             // 0x78
};

// Defined here with internal linkage, as LTCG knew it leaves r8-r11 alone.
// 0x00000001407FB3C0
static __declspec(noinline) bool sub_00000001407FB3C0(const Vector4_1407FB3C0* pValue, const Limits_1407FB3C0* pLimits)
{
    unsigned int nFlags = pLimits->nFlags;
    if ((nFlags & 1) && !Mask4_1407FB3C0(*pValue, pLimits->tMin).IsZero())
        return false;
    if ((nFlags & 2) && !Mask4_1407FB3C0(pLimits->tMax, *pValue).IsZero())
        return false;
    return true;
}

struct Desc_1407F9FA0
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F9FA0<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F9FA0<bool (*)(void*, const Array_1407EEC00*)> tOnChangedFrom;        // 0x18
    Callback_1407F9FA0<bool (*)(void*, const Array_1407EEC00*, bool)> tValidate;       // 0x28
};

struct Context_1407F9FA0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F9FA0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F9FA0* pDesc, const Array_1407EEC00* pNew, Context_1407F9FA0* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!sub_00000001407FB3C0(reinterpret_cast<const Vector4_1407FB3C0*>(&pNew->pData[i]), reinterpret_cast<const Limits_1407FB3C0*>(pDesc)))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F9FA0
bool sub_00000001407F9FA0(const Array_1407EEC00* pNew, Array_1407EEC00* pTarget, Context_1407F9FA0* pContext)
{
    Desc_1407F9FA0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EEC00 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407EDB40(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EEC00*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
