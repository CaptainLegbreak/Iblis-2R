union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Unk1400E4990Value
{
    char aData[0x10];                       // 0x00
    short n10;                              // 0x10

    Unk1400E4990Value(__m128 vData, short nTail)
    {
        n10 = nTail;
        _mm_storeu_ps((float*)aData, vData);
    }
};

void sub_00000001400AE710(Unk1400E4990Value tValue);   // 0x00000001400AE710

// Passes a copy of the 18-byte value on to 0x1400AE710.
// 0x00000001400E4990
void sub_00000001400E4990(const Unk1400E4990Value* pValue)
{
    __m128 vData = _mm_loadu_ps((const float*)pValue->aData);
    short nTail = pValue->n10;
    sub_00000001400AE710(Unk1400E4990Value(vData, nTail));
}
