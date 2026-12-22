#include <string.h>
struct Index_140FD91A0
{
    int nValue;
};
extern Index_140FD91A0 g_0000000141D38140;   // 0x0000000141D38140

struct Id_140FD91A0
{
    unsigned int nValue;
};
struct Value_140FD91A0 { char a[4]; };

// A row of values nStride bytes apart.
template<class T>
struct Span_140FD91A0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Span_140FD91A0(T* p, unsigned int c, unsigned int s) : pData(p), nCount(c), nStride(s) {}
    Span_140FD91A0 Slice(unsigned int nStart, unsigned int nSize) const { return Span_140FD91A0((T*)((char*)pData + nStart * nStride), nSize, nStride); }
};

// Something that can be evaluated for a row of particles; false when it has no values to give.
struct Sampler_140FD91A0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool Slot38(const Span_140FD91A0<Value_140FD91A0>& tOut) const;
};

struct Shape_140FD91A0
{
    virtual void Slot00();
    virtual const Sampler_140FD91A0* GetSampler() const;   // 0x08
    char aPad08[0x20];
    Index_140FD91A0 nSampler;                      // 0x28: which of an instance's samplers; the invalid one means its own
};
struct Instances_140FD91A0
{
    void* p00;                              // 0x00
    void* pTable;                           // 0x08
    void* p10;                              // 0x10
    const Id_140FD91A0* pIds;               // 0x18: an instance for each particle
};
struct Context_140FD91A0
{
    void* p00;                              // 0x00
    const Instances_140FD91A0* pInstances;      // 0x08
};
const Sampler_140FD91A0* sub_0000000140FDA520(const Shape_140FD91A0* pShape, void* pTable, unsigned int nInstance, Index_140FD91A0 nSampler);   // 0x0000000140FDA520

__forceinline void Evaluate(const Sampler_140FD91A0* pSampler, const Span_140FD91A0<Value_140FD91A0>* pOut, unsigned int nStart, unsigned int nSize)
{
    if (!pSampler || !pSampler->Slot38(pOut->Slice(nStart, nSize)))
        memset((char*)pOut->pData + nStart * pOut->nStride, 0, (nSize * pOut->nStride) > (unsigned int)sizeof(Value_140FD91A0) ? (nSize * pOut->nStride) : (unsigned int)sizeof(Value_140FD91A0));
}
// Evaluates the shape's sampler for every particle. With a sampler chosen per instance, runs of positions with the same one
// are evaluated together; where there is none, the values are zero.
// 0x0000000140FD91A0
void sub_0000000140FD91A0(const Span_140FD91A0<Value_140FD91A0>* pOut, const Shape_140FD91A0* pShape, const Context_140FD91A0* pContext)
{
    const Instances_140FD91A0* pInstances = pContext->pInstances;
    if (pShape->nSampler.nValue != g_0000000141D38140.nValue)
    {
        const unsigned int nCount = pOut->nCount;
        const Id_140FD91A0* pIds = pInstances->pIds;
        void* pTable = pInstances->pTable;
        const Index_140FD91A0 nSampler = pShape->nSampler;
        unsigned int nStart = 0;
        Id_140FD91A0 nLast = pIds[0];
        const Sampler_140FD91A0* pSampler = sub_0000000140FDA520(pShape, pTable, nLast.nValue, nSampler);
        for (unsigned int i = 1; i < nCount; ++i)
        {
            const Id_140FD91A0 nId = *(const Id_140FD91A0*)((const char*)pIds + i * 4);
            if (nId.nValue == nLast.nValue)
                continue;
            const Sampler_140FD91A0* pNext = sub_0000000140FDA520(pShape, pTable, nId.nValue, nSampler);
            if (pNext == pSampler)
                continue;
            Evaluate(pSampler, pOut, nStart, i - nStart);
            pSampler = pNext;
            nStart = i;
            nLast = nId;
        }
        if (nStart != nCount)
            Evaluate(pSampler, pOut, nStart, nCount - nStart);
    }
    else
    {
        const Sampler_140FD91A0* pSampler = pShape->GetSampler();
        Evaluate(pSampler, pOut, 0, pOut->nCount);
    }
    __assume(pInstances != nullptr);
}
