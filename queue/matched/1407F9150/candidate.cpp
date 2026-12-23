// 0x00000001407F9150: sets an array-of-unsigned-integers setting: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Buffer_1407ED9C0;
bool sub_00000001407EA3C0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407EA3C0
Buffer_1407ED9C0* sub_00000001407ED9C0(Buffer_1407ED9C0* pThis, const Buffer_1407ED9C0* pOther);   // 0x00000001407ED9C0


struct Buffer_1407ED9C0
{
    unsigned int* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Buffer_1407ED9C0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Buffer_1407ED9C0()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
    }
    // the body of 0x1407ED9C0, which the compiler put inline where the other side is a local
    __forceinline void Assign(const Buffer_1407ED9C0& tOther)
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
                        if (!sub_00000001407EA3C0(this, nOtherSize))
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
    __forceinline void CopyFrom(const Buffer_1407ED9C0& tOther)
    {
        if (&tOther != this)
        {
            const unsigned int* pSource = tOther.pData;
            unsigned int* pDest = pData;
            unsigned int nOtherSize = tOther.nSize;
            if (pSource != pDest)
            {
                nSize = 0;
                if (Hold3(pSource && nOtherSize))
                {
                    if (nOtherSize > nCapacity)
                    {
                        if (!sub_00000001407EA3C0(this, nOtherSize))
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
struct Callback_1407F9150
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

struct Desc_1407F9150
{
    unsigned int nFlags;                                                               // 0x00
    Callback_1407F9150<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_1407F9150<bool (*)(void*, const Buffer_1407ED9C0*)> tOnChangedFrom;        // 0x18
    Callback_1407F9150<bool (*)(void*, const Buffer_1407ED9C0*, bool)> tValidate;       // 0x28
    char pad38[0x30];
    unsigned int nMin;                             // 0x68
    unsigned int nMax;                             // 0x6C

    __forceinline bool IsAllowed(const unsigned int& nValue) const
    {
        const unsigned int n = nFlags;
        if ((n & 1) && nValue < nMin)
            return false;
        if ((n & 2) && nValue > nMax)
            return false;
        return true;
    }
};

struct Context_1407F9150
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_1407F9150* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_1407F9150* pDesc, const Buffer_1407ED9C0* pNew, Context_1407F9150* pContext)
{
    if (pDesc->nFlags & 3)
    {
        for (unsigned int i = 0; i < pNew->nSize; ++i)
        {
            if (!pDesc->IsAllowed(pNew->pData[i]))
                return false;
        }
    }
    if (pDesc->tValidate.IsSet() && !pDesc->tValidate(pContext->pObject, pNew, true))
        return false;
    return true;
}

// 0x00000001407F9150
bool sub_00000001407F9150(const Buffer_1407ED9C0* pNew, Buffer_1407ED9C0* pTarget, Context_1407F9150* pContext)
{
    Desc_1407F9150* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Buffer_1407ED9C0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_00000001407ED9C0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Buffer_1407ED9C0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
