// Writes max(table[index] - a * b, 0) for each element of an output range.
#include <xmmintrin.h>
struct Stream_141002E80
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Indices_141002E80
{
    const unsigned int* pData;              // 0x00
    unsigned long long n08;                 // 0x08
};
struct Inputs_141002E80
{
    char unk0x00[0xC8];
    Stream_141002E80 tA;                    // 0xC8
    Stream_141002E80 tB;                    // 0xD8
};
struct Table_141002E80
{
    char unk0x00[0x18];
    const float* pValues;                   // 0x18
};
struct Context_141002E80
{
    const Inputs_141002E80* pInputs;        // 0x00
    void* p08;                              // 0x08
    const Table_141002E80* pTable;          // 0x10
    Indices_141002E80 tIndices;             // 0x18
};
struct Job_141002E80
{
    void* p00;                              // 0x00
    const Context_141002E80* pContext;      // 0x08
};
struct Range_141002E80
{
    float* pOut;                            // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

// 0x0000000141002E80
void sub_0000000141002E80(const Range_141002E80* pRange, const Job_141002E80* pJob)
{
    const Context_141002E80* pContext = pJob->pContext;
    float* pOut = pRange->pOut;
    const Indices_141002E80 tIndices = pContext->tIndices;
    const Stream_141002E80 tB = pContext->pInputs->tB;
    const float* pValues = pContext->pTable->pValues;
    const Stream_141002E80 tA = pContext->pInputs->tA;
    const float* pEnd = (const float*)((const char*)pOut + (pRange->nCount ? pRange->nCount * pRange->nSize : 4));
    const char* pA = tA.pData;
    const char* pB = tB.pData;
    const unsigned int* pIndex = tIndices.pData;
    for (; pOut < pEnd; ++pOut)
    {
        const float fProduct = *(const float*)pA * *(const float*)pB;
        pA += tA.nStride;
        pB += tB.nStride;
        *pOut = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(pValues[*pIndex] - fProduct), _mm_setzero_ps()));
        ++pIndex;
    }
}
