// 0x00000001407F85A0: sets an array setting: the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Rgb_1407F85A0
{
    unsigned char a[3];
};

struct Array_1407EEAD0;
bool sub_00000001407EEAD0(Array_1407EEAD0* pThis, unsigned int nCapacity);   // 0x00000001407EEAD0
// iblis: differs this unit's own view of the types; same registers and sizes
Array_1407EEAD0* sub_00000001407ED940(Array_1407EEAD0* pThis, const Array_1407EEAD0* pOther);   // 0x00000001407ED940
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_1407EEAD0
{
    Rgb_1407F85A0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EEAD0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EEAD0()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407ED940, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EEAD0& tOther)
    {
        if (&tOther != this)
        {
            const Rgb_1407F85A0* pSource = tOther.pData;
            Rgb_1407F85A0* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEAD0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Rgb_1407F85A0));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EEAD0& tOther)
    {
        if (&tOther != this)
        {
            const Rgb_1407F85A0* pSource = tOther.pData;
            Rgb_1407F85A0* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEAD0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Rgb_1407F85A0));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F85A0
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

struct Desc_1407F85A0
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F85A0<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F85A0<bool (*)(void*, const Array_1407EEAD0*)> tOnChangedFrom;        // 0x18
    Callback_1407F85A0<bool (*)(void*, const Array_1407EEAD0*, bool)> tValidate;       // 0x28
};

struct Context_1407F85A0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F85A0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F85A0* pDesc, const Array_1407EEAD0* pNew, Context_1407F85A0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F85A0
bool sub_00000001407F85A0(const Array_1407EEAD0* pNew, Array_1407EEAD0* pTarget, Context_1407F85A0* pContext)
{
    Desc_1407F85A0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EEAD0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407ED940(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EEAD0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
