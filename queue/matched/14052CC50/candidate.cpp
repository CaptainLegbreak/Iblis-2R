union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Pair_14052CC50
{
    unsigned long long a, b;
};

struct Data_14052CC50
{
    Pair_14052CC50 tFirst;      // 0x00
    Pair_14052CC50 tSecond;     // 0x10

    Data_14052CC50(__m128 vFirst, __m128 vSecond)
    {
        _mm_storeu_ps((float*)&tFirst, vFirst);
        _mm_storeu_ps((float*)&tSecond, vSecond);
    }
};

struct Handle_14052CC50
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08

    Handle_14052CC50(Handle_14052CC50&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
};

struct Owner_14052CC50
{
    char pad0[0x8];         // 0x00
    Data_14052CC50 tData;   // 0x08
};

void sub_00000001404E95A0(Data_14052CC50 tData, Handle_14052CC50 tHandle);   // 0x00000001404E95A0

// Passes a copy of the owner's 32-byte data and the moved handle on to 0x1404E95A0.
// 0x000000014052CC50
void sub_000000014052CC50(Owner_14052CC50* pOwner, Handle_14052CC50* pHandle)
{
    __m128 vFirst = _mm_loadu_ps((const float*)&pOwner->tData.tFirst);
    __m128 vSecond = _mm_loadu_ps((const float*)&pOwner->tData.tSecond);
    sub_00000001404E95A0(Data_14052CC50(vFirst, vSecond), static_cast<Handle_14052CC50&&>(*pHandle));
}
