
// 0x140794420's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140794420 {
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
} __m128i;

typedef union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
} __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);
extern "C" __m128 _mm_castsi128_ps(__m128i tValue);
extern "C" __m128i _mm_set1_epi32(int nValue);

// Fills nCount ints with nValue: when the array is int-aligned and holds at least 8, scalar up to 16-byte
// alignment and then eight at a time; the rest one at a time.
// 0x0000000140794420
static __declspec(noinline) void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount)
{
    unsigned int* p = pValues;
    unsigned int* pEnd = pValues + nCount;
    unsigned int* pTailEnd = pEnd;
    if ((((unsigned long long)p & 3) == 0) & (nCount >= 8))
    {
        __m128i vValue = _mm_set1_epi32((int)nValue);
        while (((unsigned long long)p & 0xF) && p < pEnd)
        {
            *p = nValue;
            ++p;
        }
        pEnd -= 8;
        for (; p <= pEnd; p += 8)
        {
            _mm_storeu_ps((float*)p, _mm_castsi128_ps(vValue));
            _mm_storeu_ps((float*)(p + 4), _mm_castsi128_ps(vValue));
        }
    }
    for (; p < pTailEnd; ++p)
        *p = nValue;
}
}
struct Span_140F7FD90 { void* pData; unsigned int nCount; unsigned int nStride; };
struct IndexSpan_140F7FD90 { unsigned int* pData; unsigned int nCount; unsigned int nStride; };
struct Flag_140F7FD90 { unsigned char nLow : 2; unsigned char bSet : 1; unsigned char nRest : 5; };
struct Table_140F7FD90 { char pad00[0x48]; Flag_140F7FD90* pFlags; };
struct Node_140F7FD90 { char pad00[0x10]; Table_140F7FD90* pTable; IndexSpan_140F7FD90 tIndices; int nIndex; };
struct Arg_140F7FD90 { char pad00[8]; Node_140F7FD90* pNode; };

static __forceinline void call_140794420(void* a0, int a1, int a2) { callee_140794420::sub_0000000140794420((unsigned int*)a0, (unsigned int)a1, (unsigned int)a2); }

// 0x0000000140F7FD90
void sub_0000000140F7FD90(Span_140F7FD90* pDst, Arg_140F7FD90* pArg)
{
    Node_140F7FD90* pNode = pArg->pNode;
    Flag_140F7FD90* pFlags = pNode->pTable->pFlags;
    int nIndex = pNode->nIndex;
    if (nIndex >= 0)
    {
        call_140794420(pDst->pData, pFlags[(unsigned int)nIndex].bSet ? -1 : 0, pDst->nCount);
        return;
    }
    IndexSpan_140F7FD90 tIndices = pNode->tIndices;
    int* pOut = (int*)pDst->pData;
    unsigned int nBytes = pDst->nStride ? pDst->nStride * pDst->nCount : 4;
    int* pEnd = (int*)((char*)pOut + nBytes);
    const unsigned int* pIn = tIndices.pData;
    for (; pOut < pEnd; ++pOut, ++pIn)
        *pOut = pFlags[*pIn].bSet ? -1 : 0;
}
