// Stores the screen size and its reciprocal as one vector {1/width, 1/height, width, height} at 0x730.
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" void _mm_storeu_ps(float* pDest, __m128 v);

struct D2Screen140988710Strc
{
    char pad0x0000[0xEED8];
    unsigned int nWidth;                // 0xEED8
    unsigned int nHeight;               // 0xEEDC
};

D2Screen140988710Strc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the result is read here: it returns the object that holds the screen size

struct D2Object140988710Strc
{
    char pad0x000[0x730];
    float aScreenSize[4];               // 0x730
};

// 0x0000000140988710
void sub_0000000140988710(D2Object140988710Strc* pObject)
{
    D2Screen140988710Strc* pScreen = sub_000000014085BA30();
    float fWidth = static_cast<float>(pScreen->nWidth);
    float fHeight = static_cast<float>(pScreen->nHeight);
    __m128 vSize;
    vSize.m128_f32[0] = 1.0f / fWidth;
    vSize.m128_f32[1] = 1.0f / fHeight;
    vSize.m128_f32[2] = fWidth;
    vSize.m128_f32[3] = fHeight;
    _mm_storeu_ps(pObject->aScreenSize, vSize);
}
