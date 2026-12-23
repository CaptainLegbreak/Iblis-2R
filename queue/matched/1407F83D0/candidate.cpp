// 0x00000001407F83D0: sets an array setting: the setting's validator must accept the new array;
// the old value is kept while the change callbacks run, and put back when one refuses.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_1407EEA40;
bool sub_00000001407EEA40(Array_1407EEA40* pThis, unsigned int nCapacity);   // 0x00000001407EEA40
// iblis: differs this unit's own view of the types; same registers and sizes
Array_1407EEA40* sub_00000001407ED8C0(Array_1407EEA40* pThis, const Array_1407EEA40* pOther);   // 0x00000001407ED8C0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_1407EEA40
{
    unsigned short* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407EEA40() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_1407EEA40()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407ED8C0, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Array_1407EEA40& tOther)
    {
        if (&tOther != this)
        {
            const unsigned short* pSource = tOther.pData;
            unsigned short* pDest = pData;
            if (pSource != pDest)
            {
                nSize = 0;
                unsigned int nOtherSize;
                if (pSource && (nOtherSize = tOther.nSize) != 0)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEA40(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned short));
                }
            }
        }
    }
    // the same with the size read first, as the copy into the empty local has it
    __forceinline void CopyFrom(const Array_1407EEA40& tOther)
    {
        if (&tOther != this)
        {
            const unsigned short* pSource = tOther.pData;
            unsigned short* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (pSource && nOtherSize)
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EEA40(this, nOtherSize))
                            return;
                        pDest = pData;
                    }
                    nSize = nOtherSize;
                    memcpy(pDest, pSource, nOtherSize * sizeof(unsigned short));
                }
            }
        }
    }
};

template <typename F>
struct Callback_1407F83D0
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

struct Desc_1407F83D0
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F83D0<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F83D0<bool (*)(void*, const Array_1407EEA40*)> tOnChangedFrom;        // 0x18
    Callback_1407F83D0<bool (*)(void*, const Array_1407EEA40*, bool)> tValidate;       // 0x28
};

struct Context_1407F83D0
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F83D0* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F83D0* pDesc, const Array_1407EEA40* pNew, Context_1407F83D0* pContext)
{
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F83D0
bool sub_00000001407F83D0(const Array_1407EEA40* pNew, Array_1407EEA40* pTarget, Context_1407F83D0* pContext)
{
    Desc_1407F83D0* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Array_1407EEA40 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407ED8C0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Array_1407EEA40*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
