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

namespace {
// 0x00000001407E8030
__declspec(noinline) bool sub_00000001407E8030(float fValue)
{
	if (FloatBits(fValue) == 0x7F800000)
	{
		return false;
	}
	if (FloatBits(fValue) == 0xFF800000)
	{
		return false;
	}
	if ((FloatBits(fValue) & 0x7FFFFFFF) > 0x7F800000)
	{
		return false;
	}
	return true;
}
}

struct Vector3_140932EE0
{
    float aValues[3];
};

// Checks that all three components of a vector are finite: builds a mask per component, then looks for a zero.
// 0x0000000140932EE0
bool sub_0000000140932EE0(const Vector3_140932EE0* pVector)
{
    unsigned int aMask[3];
    aMask[0] = (unsigned int)!sub_00000001407E8030(pVector->aValues[0]) - 1;
    aMask[1] = (unsigned int)!sub_00000001407E8030(pVector->aValues[1]) - 1;
    aMask[2] = (unsigned int)!sub_00000001407E8030(pVector->aValues[2]) - 1;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!aMask[i])
            return false;
    }
    return true;
}
