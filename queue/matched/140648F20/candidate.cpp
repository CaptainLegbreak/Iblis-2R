union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" float _mm_cvtss_f32(__m128 tValue);

struct Vector_140648F20
{
	float fX;   // 0x00
	float fY;   // 0x04
	float fZ;   // 0x08
};

struct Result_140648F20
{
	void* p0;   // 0x00
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Camera_1405F9FB0;
Camera_1405F9FB0* sub_0000000140872F80();   // 0x0000000140872F80
void sub_00000001408D8F60(void* pThis, const Vector_140648F20* pVector, Result_140648F20* pResult);   // 0x00000001408D8F60

static inline Vector_140648F20 ToVector_140648F20(__m128 tValue)
{
	Vector_140648F20 tVector;
	tVector.fX = _mm_cvtss_f32(tValue);
	tVector.fY = _mm_cvtss_f32(_mm_shuffle_ps(tValue, tValue, 0x55));
	tVector.fZ = _mm_cvtss_f32(_mm_shuffle_ps(tValue, tValue, 0xAA));
	return tVector;
}

// 0x0000000140648F20
void sub_0000000140648F20(void* pUnused, const __m128* pPosition)
// iblis: differs the first argument is not read
{
	Vector_140648F20 tVector = ToVector_140648F20(*pPosition);
	sub_000000014085BA30();
	void* pManager = sub_0000000140872F80();
	Result_140648F20 tResult;
	sub_00000001408D8F60(pManager, &tVector, &tResult);
}
