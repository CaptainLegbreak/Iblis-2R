// 0x0000000140787650: sets an array setting: the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Array_1407792A0;
bool sub_00000001407792A0(Array_1407792A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0
Array_1407792A0* sub_000000014077C8A0(Array_1407792A0* pThis, const Array_1407792A0* pOther);   // 0x000000014077C8A0

struct Array_1407792A0
{
    unsigned int* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407792A0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407792A0()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
    }
    // the body of 0x14077C8A0, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407792A0& tOther)
    {
        if (&tOther != this)
        {
            const unsigned int* pSource = tOther.pData;
            unsigned int* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407792A0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned int));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407792A0& tOther)
    {
        if (&tOther != this)
        {
            const unsigned int* pSource = tOther.pData;
            unsigned int* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407792A0(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned int));
                }
            }
        }
    }
};

template <typename F>
struct Callback_140787650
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

struct Desc_140787650
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140787650<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140787650<bool (*)(void*, const Array_1407792A0*)> tOnChangedFrom;        // 0x18
    Callback_140787650<bool (*)(void*, const Array_1407792A0*, bool)> tValidate;       // 0x28
};

struct Context_140787650
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140787650* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140787650* pDesc, const Array_1407792A0* pNew, Context_140787650* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x0000000140787650
bool sub_0000000140787650(const Array_1407792A0* pNew, Array_1407792A0* pTarget, Context_140787650* pContext)
{
    Desc_140787650* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407792A0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C8A0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407792A0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
