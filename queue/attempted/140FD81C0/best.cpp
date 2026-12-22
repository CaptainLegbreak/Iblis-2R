#include <string.h>
struct Index_140FD81C0
{
    int nValue;
};
extern Index_140FD81C0 g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }

inline const unsigned int& MaxRef(const unsigned int& a, const unsigned int& b) { return a > b ? a : b; }

struct Id_140FD81C0
{
    unsigned int nValue;
};
struct Value_140FD81C0 { char a[4]; };
struct Source_140FD81C0 { float a[4]; };

// A row of values nStride bytes apart.
template<class T>
struct Span_140FD81C0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Span_140FD81C0(T* p, unsigned int c, unsigned int s) : pData(p), nCount(c), nStride(s) {}
    Span_140FD81C0 Slice(unsigned int nStart, unsigned int nSize) const { return Span_140FD81C0((T*)((char*)pData + nStart * nStride), nSize, nStride); }
    void Clear() const
    {
        const unsigned int nBytes = nCount * nStride;
        memset(pData, 0, nBytes > (unsigned int)sizeof(T) ? nBytes : (unsigned int)sizeof(T));
    }
};

// Something that can be evaluated at a row of positions; false when it has no values to give.
struct Sampler_140FD81C0
{
    virtual void Slot00();
    virtual bool Slot08(const Span_140FD81C0<const Source_140FD81C0>& tIn, const Span_140FD81C0<Value_140FD81C0>& tOut) const;
};

struct Shape_140FD81C0
{
    virtual void Slot00();
    virtual const Sampler_140FD81C0* GetSampler() const;   // 0x08
    char aPad08[0x20];
    Index_140FD81C0 nSampler;                      // 0x28: which of an instance's samplers; the invalid one means its own
};
struct Instances_140FD81C0
{
    void* p00;                              // 0x00
    void* pTable;                           // 0x08
    void* p10;                              // 0x10
    const Id_140FD81C0* pIds;               // 0x18: an instance for each position
};
struct Context_140FD81C0
{
    void* p00;                              // 0x00
    const Instances_140FD81C0* pInstances;      // 0x08
};
const Sampler_140FD81C0* sub_0000000140FDA520(const Shape_140FD81C0* pShape, void* pTable, unsigned int nInstance, Index_140FD81C0 nSampler);   // 0x0000000140FDA520

__forceinline void Evaluate(const Sampler_140FD81C0* pSampler, const Span_140FD81C0<const Source_140FD81C0>* pIn, const Span_140FD81C0<Value_140FD81C0>* pOut, unsigned int nStart, unsigned int nSize)
{
    if (!pSampler || !pSampler->Slot08(pIn->Slice(nStart, nSize), pOut->Slice(nStart, nSize)))
        memset((char*)pOut->pData + nStart * pOut->nStride, 0, (nSize * pOut->nStride) > (unsigned int)sizeof(Value_140FD81C0) ? (nSize * pOut->nStride) : (unsigned int)sizeof(Value_140FD81C0));
}
// Evaluates the shape's sampler at every position. With a sampler chosen per instance, runs of positions with the same one
// are evaluated together; where there is none, the values are zero.
// 0x0000000140FD81C0
void sub_0000000140FD81C0(const Span_140FD81C0<Value_140FD81C0>* pOut, const Shape_140FD81C0* pShape, const Span_140FD81C0<const Source_140FD81C0>* pIn, const Context_140FD81C0* pContext)
{
    const Instances_140FD81C0* pInstances = pContext->pInstances;
    __assume(pInstances != nullptr);
    if (pShape->nSampler.nValue != g_0000000141D38140.nValue)
    {
        const unsigned int nCount = pOut->nCount;
        void* pTable = pInstances->pTable;
        const Id_140FD81C0* pIds = pInstances->pIds;
        const Index_140FD81C0 nSampler = pShape->nSampler;
        unsigned int nStart = 0;
        Id_140FD81C0 nLast = pIds[0];
        const Sampler_140FD81C0* pSampler = sub_0000000140FDA520(pShape, pTable, nLast.nValue, nSampler);
        for (unsigned int i = 1; i < nCount; ++i)
        {
            const Id_140FD81C0 nId = pIds[i];
            if (nId.nValue == nLast.nValue)
                continue;
            const Sampler_140FD81C0* pNext = sub_0000000140FDA520(pShape, pTable, nId.nValue, nSampler);
            if (pNext == pSampler)
                continue;
            Evaluate(pSampler, pIn, pOut, nStart, i - nStart);
            pSampler = pNext;
            nStart = i;
            nLast = nId;
        }
        if (nStart != nCount)
            Evaluate(pSampler, pIn, pOut, nStart, nCount - nStart);
    }
    else
    {
        const Sampler_140FD81C0* pSampler = pShape->GetSampler();
        Evaluate(pSampler, pIn, pOut, 0, pOut->nCount);
    }
}
