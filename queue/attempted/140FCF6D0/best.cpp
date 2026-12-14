// 0x0000000140FCF6D0  writes packed vertices: an index (times 4) from one stream, and from a float stream the
// x and y offset by 1.0 and packed as two 16-bit values plus the z component's bits.

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;

extern "C" __m128i _mm_set1_epi32(int n);
extern "C" __m128 _mm_castsi128_ps(__m128i v);
extern "C" __m128i _mm_castps_si128(__m128 v);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
extern "C" __m128i _mm_srli_epi32(__m128i v, int nCount);
extern "C" int _mm_cvtsi128_si32(__m128i v);

struct Stream_140FCF6D0
{
    const char* pData;              // 0x00
    unsigned int nUnused;           // 0x08
    unsigned int nStride;           // 0x0C
};

struct Output_140FCF6D0
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

struct Vertex_140FCF6D0
{
    int nIndex;                     // 0x00
    unsigned int nPacked;           // 0x04
    int nZ;                         // 0x08
};

extern const __m128 g_0000000141825180;   // 0x0000000141825180

// 0x0000000140FCF6D0
void sub_0000000140FCF6D0(Output_140FCF6D0* pOutput, const Stream_140FCF6D0* pIndices, const Stream_140FCF6D0* pPositions)
{
    Stream_140FCF6D0 indices = *pIndices;
    Stream_140FCF6D0 positions = *pPositions;
    unsigned int nStride = pOutput->nStride ? pOutput->nStride : 12;
    char* pOut = pOutput->pData;
    __m128i vMask = _mm_set1_epi32(0xFFFF);
    char* pEnd = pOut + nStride * pOutput->nCount;
    const char* pIndex = indices.pData;
    const char* pPosition = positions.pData;
    while (pOut < pEnd)
    {
        __m128 vPosition = _mm_loadu_ps((const float*)pPosition);
        int nIndex = *(const int*)pIndex;
        pPosition += positions.nStride;
        Vertex_140FCF6D0* pVertex = (Vertex_140FCF6D0*)pOut;
        pVertex->nIndex = nIndex << 2;
        __m128 vSum = _mm_add_ps(g_0000000141825180, vPosition);
        pVertex->nZ = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(vPosition, vPosition, 0xAA)));
        pIndex += indices.nStride;
        __m128 vBits = _mm_and_ps(_mm_castsi128_ps(vMask), _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(vSum), 7)));
        unsigned int nLow = _mm_cvtsi128_si32(_mm_castps_si128(vBits));
        unsigned int nHigh = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(vBits, vBits, 0x55)));
        pVertex->nPacked = (nHigh << 16) | nLow;
        pOut += nStride;
    }
}
