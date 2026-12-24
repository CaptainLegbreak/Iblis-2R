union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
	unsigned long long m128_u64[2];
	char m128_i8[16];
	short m128_i16[8];
	int m128_i32[4];
	long long m128_i64[2];
	unsigned char m128_u8[16];
	unsigned short m128_u16[8];
	unsigned int m128_u32[4];
};

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
	char m128i_i8[16];
	short m128i_i16[8];
	int m128i_i32[4];
	long long m128i_i64[2];
	unsigned char m128i_u8[16];
	unsigned short m128i_u16[8];
	unsigned int m128i_u32[4];
	unsigned long long m128i_u64[2];
};

extern "C" __m128 _mm_set_ss(float f);
extern "C" __m128i _mm_castps_si128(__m128 v);
extern "C" int _mm_cvtsi128_si32(__m128i v);

static unsigned int FloatBits(float f)
{
	return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

extern void* g_0000000141D3BC38;   // 0x0000000141D3BC38

namespace
{
// The verified error-flag setter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did.
// 0x0000000140795140
__declspec(noinline) void sub_0000000140795140(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}
}
int sub_0000000140797F20(char* szBuffer, unsigned __int64 nSize, const char* szFormat, void* pLocale, ...);   // 0x0000000140797F20
// iblis: differs the verified prototype names args 3 and 4 as a count and a format; callers pass a format and a locale

struct Writer_140797FA0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    unsigned int* pFlags;                   // 0x20
};

// 0x0000000140797FA0
int sub_0000000140797FA0(Writer_140797FA0* pWriter, char* szBuffer, unsigned int nSize, const char* szFormat,
                         const float* pValue)
{
    float fValue = *pValue;
    if ((FloatBits(fValue) & 0x7FFFFFFF) > 0x7F800000)
    {
        if (pWriter->pFlags)
        {
            sub_0000000140795140(pWriter->pFlags, (void*)"Cannot serialize NaN value: Using zero instead (raw NaN = %08X)",
                                 *(const unsigned int*)pValue);
        }
        fValue = 0.0f;
    }
    return sub_0000000140797F20(szBuffer, nSize, szFormat, g_0000000141D3BC38, (double)fValue);
}
