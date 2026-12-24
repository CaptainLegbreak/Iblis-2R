union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" float _mm_cvtss_f32(__m128 tValue);

struct Vector_1405D9570
{
	float fX;   // 0x00
	float fY;   // 0x04
	float fZ;   // 0x08
};

struct Result_1405D9570
{
	void* p0;   // 0x00
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Camera_14058B180;
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40
void sub_0000000140867A60(void* pThis, const Vector_1405D9570* pVector, Result_1405D9570* pResult);   // 0x0000000140867A60

static inline Vector_1405D9570 ToVector_1405D9570(__m128 tValue)
{
	Vector_1405D9570 tVector;
	tVector.fX = _mm_cvtss_f32(tValue);
	tVector.fY = _mm_cvtss_f32(_mm_shuffle_ps(tValue, tValue, 0x55));
	tVector.fZ = _mm_cvtss_f32(_mm_shuffle_ps(tValue, tValue, 0xAA));
	return tVector;
}

// 0x00000001405D9570
void sub_00000001405D9570(void* pUnused, const __m128* pPosition)
// iblis: differs the first argument is not read
{
	Vector_1405D9570 tVector = ToVector_1405D9570(*pPosition);
	sub_00000001407EA880();
	void* pManager = sub_0000000140801D40();
	Result_1405D9570 tResult;
	sub_0000000140867A60(pManager, &tVector, &tResult);
}
