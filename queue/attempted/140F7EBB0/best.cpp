// Writes max(table[index] - a * b, 0) for each element of an output range.
#include <xmmintrin.h>
struct Stream_140F7EBB0
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Indices_140F7EBB0
{
    const unsigned int* pData;              // 0x00
    unsigned long long n08;                 // 0x08
};
struct Inputs_140F7EBB0
{
    char unk0x00[0xC8];
    Stream_140F7EBB0 tA;                    // 0xC8
    Stream_140F7EBB0 tB;                    // 0xD8
};
struct Table_140F7EBB0
{
    char unk0x00[0x18];
    const float* pValues;                   // 0x18
};
struct Context_140F7EBB0
{
    const Inputs_140F7EBB0* pInputs;        // 0x00
    void* p08;                              // 0x08
    const Table_140F7EBB0* pTable;          // 0x10
    Indices_140F7EBB0 tIndices;             // 0x18
};
struct Job_140F7EBB0
{
    void* p00;                              // 0x00
    const Context_140F7EBB0* pContext;      // 0x08
};
struct Range_140F7EBB0
{
    float* pOut;                            // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

// 0x0000000140F7EBB0
void sub_0000000140F7EBB0(const Range_140F7EBB0* pRange, const Job_140F7EBB0* pJob)
{
    const Context_140F7EBB0* pContext = pJob->pContext;
    float* pOut = pRange->pOut;
    const Indices_140F7EBB0 tIndices = pContext->tIndices;
    const Stream_140F7EBB0 tB = pContext->pInputs->tB;
    const float* pValues = pContext->pTable->pValues;
    const Stream_140F7EBB0 tA = pContext->pInputs->tA;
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
