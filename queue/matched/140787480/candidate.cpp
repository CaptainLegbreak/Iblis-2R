// 0x0000000140787480: sets an array setting: the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Rgb_140787480
{
    unsigned char a[3];
};

struct Array_14077D9B0;
bool sub_000000014077D9B0(Array_14077D9B0* pThis, unsigned int nCapacity);   // 0x000000014077D9B0
// iblis: differs this unit's own view of the types; same registers and sizes
Array_14077D9B0* sub_000000014077C820(Array_14077D9B0* pThis, const Array_14077D9B0* pOther);   // 0x000000014077C820
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_14077D9B0
{
    Rgb_140787480* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_14077D9B0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_14077D9B0()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077C820, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_14077D9B0& tOther)
    {
        if (&tOther != this)
        {
            const Rgb_140787480* pSource = tOther.pData;
            Rgb_140787480* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077D9B0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Rgb_140787480));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_14077D9B0& tOther)
    {
        if (&tOther != this)
        {
            const Rgb_140787480* pSource = tOther.pData;
            Rgb_140787480* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_000000014077D9B0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(Rgb_140787480));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140787480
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

struct Desc_140787480
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140787480<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140787480<bool (*)(void*, const Array_14077D9B0*)> tOnChangedFrom;        // 0x18
    Callback_140787480<bool (*)(void*, const Array_14077D9B0*, bool)> tValidate;       // 0x28
};

struct Context_140787480
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140787480* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140787480* pDesc, const Array_14077D9B0* pNew, Context_140787480* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140787480
bool sub_0000000140787480(const Array_14077D9B0* pNew, Array_14077D9B0* pTarget, Context_140787480* pContext)
{
    Desc_140787480* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_14077D9B0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C820(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_14077D9B0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
