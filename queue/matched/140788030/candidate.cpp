// 0x0000000140788030: sets an array-of-unsigned-integers setting: every entry must pass the enabled size limits and the
// setting's validator; the old value is kept while the change callbacks run, and put back when one refuses.
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Buffer_14077C8A0;
bool sub_00000001407792A0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0
Buffer_14077C8A0* sub_000000014077C8A0(Buffer_14077C8A0* pThis, const Buffer_14077C8A0* pOther);   // 0x000000014077C8A0


struct Buffer_14077C8A0
{
    unsigned int* pData;    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Buffer_14077C8A0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Buffer_14077C8A0()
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
    __forceinline void Assign(const Buffer_14077C8A0& tOther)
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
    __forceinline void CopyFrom(const Buffer_14077C8A0& tOther)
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
struct Callback_140788030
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

struct Desc_140788030
{
    unsigned int nFlags;                                                               // 0x00
    Callback_140788030<bool (*)(void*)> tOnChanged;                                    // 0x08
    Callback_140788030<bool (*)(void*, const Buffer_14077C8A0*)> tOnChangedFrom;        // 0x18
    Callback_140788030<bool (*)(void*, const Buffer_14077C8A0*, bool)> tValidate;       // 0x28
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

struct Context_140788030
{
    char* pObject;                          // 0x00
    void* p08;                              // 0x08
    Desc_140788030* pDesc;                  // 0x10
};

static __forceinline bool Validate(const Desc_140788030* pDesc, const Buffer_14077C8A0* pNew, Context_140788030* pContext)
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

// 0x0000000140788030
bool sub_0000000140788030(const Buffer_14077C8A0* pNew, Buffer_14077C8A0* pTarget, Context_140788030* pContext)
{
    Desc_140788030* pDesc = pContext->pDesc;
    if (!Validate(pDesc, pNew, pContext))
        return false;
    Buffer_14077C8A0 tOld;
    const bool bNotify = pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChanged.IsSet();
    if (bNotify)
        tOld.CopyFrom(*pTarget);
    sub_000000014077C8A0(pTarget, pNew);
    if (!bNotify)
        return true;
    if ((!pDesc->tOnChangedFrom.IsSet() || pDesc->tOnChangedFrom(pContext->pObject, static_cast<const Buffer_14077C8A0*>(&tOld)))
        && (!pDesc->tOnChanged.IsSet() || pDesc->tOnChanged(pContext->pObject)))
        return true;
    pTarget->Assign(tOld);
    return false;
}
