union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
union __declspec(intrin_type) __declspec(align(16)) __m128d
{
    double m128d_f64[2];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);
extern "C" __m128d _mm_load_sd(const double* p);
extern "C" void _mm_store_sd(double* p, __m128d v);
extern "C" void* memcpy(void* d, const void* s, unsigned long long n);
#pragma intrinsic(memcpy)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Value_14059B660
{
    float aValues[6];                       // 0x00
    Value_14059B660(__m128 vLow, __m128d vHigh)
    {
        _mm_storeu_ps(&aValues[0], vLow);
        _mm_store_sd((double*)&aValues[4], vHigh);
    }
    Value_14059B660(const Value_14059B660& other)
    {
        _mm_storeu_ps(&aValues[0], _mm_loadu_ps(&other.aValues[0]));
        _mm_store_sd((double*)&aValues[4], _mm_load_sd((const double*)&other.aValues[4]));
    }
};

struct Handle_14059B660
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14059B660(Handle_14059B660&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
    ~Handle_14059B660();
};

void sub_0000000140557450(Value_14059B660 value, Handle_14059B660 handle);   // 0x0000000140557450

struct Owner_14059B660
{
    void* pVtbl;                            // 0x00
    Value_14059B660 value;                  // 0x08
};

// 0x000000014059B660
void sub_000000014059B660(const Owner_14059B660* pOwner, Handle_14059B660&& handle)
{
    __m128 vLow = _mm_loadu_ps(&pOwner->value.aValues[0]);
    __m128d vHigh = _mm_load_sd((const double*)&pOwner->value.aValues[4]);
    sub_0000000140557450(Value_14059B660(vLow, vHigh), static_cast<Handle_14059B660&&>(handle));
}
