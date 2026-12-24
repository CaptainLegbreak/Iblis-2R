// 0x00000001407870E0: sets an array setting: the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_14077D890;
bool sub_000000014077D890(Array_14077D890* pThis, unsigned int nCapacity);   // 0x000000014077D890
// iblis: differs this unit's own view of the types; same registers and sizes
Array_14077D890* sub_000000014077C720(Array_14077D890* pThis, const Array_14077D890* pOther);   // 0x000000014077C720
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_14077D890
{
    unsigned char* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_14077D890() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_14077D890()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077C720, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_14077D890& tOther)
    {
        if (&tOther != this)
        {
            const unsigned char* pSource = tOther.pData;
            unsigned char* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077D890(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned char));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_14077D890& tOther)
    {
        if (&tOther != this)
        {
            const unsigned char* pSource = tOther.pData;
            unsigned char* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077D890(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned char));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407870E0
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

struct Desc_1407870E0
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407870E0<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407870E0<bool (*)(void*, const Array_14077D890*)> tOnChangedFrom;        // 0x18
    Callback_1407870E0<bool (*)(void*, const Array_14077D890*, bool)> tValidate;       // 0x28
};

struct Context_1407870E0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407870E0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407870E0* pDesc, const Array_14077D890* pNew, Context_1407870E0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407870E0
bool sub_00000001407870E0(const Array_14077D890* pNew, Array_14077D890* pTarget, Context_1407870E0* pContext)
{
    Desc_1407870E0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_14077D890 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C720(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_14077D890*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
