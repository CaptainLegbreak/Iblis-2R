union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);

extern float g_0000000141735F64;   // 0x0000000141735F64
// -FLT_MAX

// A node of the small circular lists that say which values each direction belongs to.
struct Link_14071C5E0
{
    unsigned char n00;                      // 0x00
    unsigned char nValue;                   // 0x01
    unsigned char n02;                      // 0x02
    unsigned char nNext;                    // 0x03
};

struct Directions_14071C5E0
{
    char aPad00[0x18];
    __m128* pDirections;                    // 0x18
    unsigned char* pFirstLinks;             // 0x20
    Link_14071C5E0* pLinks;                 // 0x28
    char aPad30[4];
    int nDirections;                        // 0x34

    int FindBest(const __m128& tDirection, int nValue) const;
};

// Index of the direction (with nValue in its list) that points most along tDirection, by the xyz dot product;
// -1 when none qualifies.
// 0x000000014071C5E0
int Directions_14071C5E0::FindBest(const __m128& tDirection, int nValue) const
{
    int nBest = -1;
    float fBest = g_0000000141735F64;
    for (int i = 0; i < nDirections; ++i)
    {
        __m128 tProduct = _mm_mul_ps(tDirection, pDirections[i]);
        float fDot = _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(tProduct, tProduct, 0x55),
            _mm_shuffle_ps(tProduct, tProduct, 0x00)), _mm_shuffle_ps(tProduct, tProduct, 0xAA)));
        if (fDot > fBest)
        {
            unsigned int nFirst = pFirstLinks[i];
            unsigned int nLink = nFirst;
            do
            {
                if (pLinks[nLink].nValue == nValue)
                {
                    fBest = fDot;
                    nBest = i;
                    break;
                }
                nLink = pLinks[nLink].nNext;
            } while (nLink != nFirst);
        }
    }
    return nBest;
}
