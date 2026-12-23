union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned __int64 m128_u64[2];
    __int32 m128_i32[4];
};
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    __int8 m128i_i8[16];
    __int32 m128i_i32[4];
    __int64 m128i_i64[2];
};
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128i _mm_castps_si128(__m128 vValue);
extern "C" int _mm_cvtsi128_si32(__m128i vValue);

inline int FloatBits(float fValue) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(fValue))); }

void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

struct Blob_140FCA000
{
    void* pData;    // +0x00
    int nSize;      // +0x08
    int nFormat;    // +0x0C
};

class Source_140FCA000
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual float GetId();
};

struct Owner_140FCA000
{
    char pad00[0x18];
    Source_140FCA000* pSource;   // +0x18

    bool Apply(const Blob_140FCA000* pBlob);
};

// 0x0000000140FCA000
bool Owner_140FCA000::Apply(const Blob_140FCA000* pBlob)
{
    if (!pSource || !pBlob->pData || !pBlob->nSize || pBlob->nFormat != 4)
    {
        return false;
    }
    const int nSize = pBlob->nSize;
    float fId = pSource->GetId();
    sub_0000000140805540((unsigned int*)pBlob->pData, FloatBits(fId), nSize);
    return true;
}
