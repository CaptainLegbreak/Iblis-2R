union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Pair_14059B580
{
    unsigned long long a, b;
};

struct Data_14059B580
{
    Pair_14059B580 tFirst;      // 0x00
    Pair_14059B580 tSecond;     // 0x10

    Data_14059B580(__m128 vFirst, __m128 vSecond)
    {
        _mm_storeu_ps((float*)&tFirst, vFirst);
        _mm_storeu_ps((float*)&tSecond, vSecond);
    }
};

struct Handle_14059B580
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08

    Handle_14059B580(Handle_14059B580&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
};

struct Owner_14059B580
{
    char pad0[0x8];         // 0x00
    Data_14059B580 tData;   // 0x08
};

void sub_0000000140557E40(Data_14059B580 tData, Handle_14059B580 tHandle);   // 0x0000000140557E40

// Passes a copy of the owner's 32-byte data and the moved handle on to 0x140557E40.
// 0x000000014059B580
void sub_000000014059B580(Owner_14059B580* pOwner, Handle_14059B580* pHandle)
{
    __m128 vFirst = _mm_loadu_ps((const float*)&pOwner->tData.tFirst);
    __m128 vSecond = _mm_loadu_ps((const float*)&pOwner->tData.tSecond);
    sub_0000000140557E40(Data_14059B580(vFirst, vSecond), static_cast<Handle_14059B580&&>(*pHandle));
}
