
// 0x140805540's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140805540 {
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
// 0x0000000140805540
static __declspec(noinline) void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount)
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
static __forceinline void call_140805540(void* a0, int a1, int a2) { callee_140805540::sub_0000000140805540((unsigned int*)a0, (unsigned int)a1, (unsigned int)a2); }

struct Column_1410033F0
{
    char unk0x00[0x48];
    signed char* pSigns;                        // 0x48
};

struct Range_1410033F0
{
    const unsigned int* pIndices;               // 0x00
    void* pEnd;                                 // 0x08
};

struct Node_1410033F0
{
    char unk0x00[0x10];
    Column_1410033F0* pColumn;                  // 0x10
    Range_1410033F0 tRange;                     // 0x18
    int nIndex;                                 // 0x28
};

struct Source_1410033F0
{
    void* p00;                                  // 0x00
    Node_1410033F0* pNode;                      // 0x08
};

struct Output_1410033F0
{
    int* pData;                                 // 0x00
    int nCount;                                 // 0x08
    int nRows;                                  // 0x0C
};

// Writes the sign mask (0 or -1) of the column's entries into the output: one entry repeated when the node has a single
// index, otherwise one per index in its range.
// 0x00000001410033F0
void sub_00000001410033F0(Output_1410033F0* pOut, Source_1410033F0* pSource)
{
    Node_1410033F0* pNode = pSource->pNode;
    signed char* pSigns = pNode->pColumn->pSigns;
    int nIndex = pNode->nIndex;
    if (nIndex >= 0)
    {
        call_140805540(pOut->pData, pSigns[(unsigned int)nIndex] < 0 ? -1 : 0, pOut->nCount);
        return;
    }
    Range_1410033F0 tRange = pNode->tRange;
    int* pData = pOut->pData;
    unsigned int nBytes = pOut->nRows ? pOut->nRows * pOut->nCount : 4;
    int* pEnd = (int*)((char*)pData + nBytes);
    const unsigned int* pIndices = tRange.pIndices;
    for (; pData < pEnd; ++pData)
        *pData = pSigns[*pIndices++] >> 7;
}
