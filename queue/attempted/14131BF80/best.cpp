// iblis: std:c++17
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i vValue);

struct Registry_14131BF80
{
    void* aSlots[6];            // 0x00
    void* volatile pExtra;      // 0x30

    Registry_14131BF80()
    {
        pExtra = 0;
        __m128i vFirst = _mm_setzero_si128();
        __m128i vSecond = _mm_setzero_si128();
        _mm_storeu_si128((__m128i*)&aSlots[0], vFirst);
        _mm_storeu_si128((__m128i*)&aSlots[2], vSecond);
        _mm_storeu_si128((__m128i*)&aSlots[4], vFirst);
    }
    ~Registry_14131BF80();      // 0x00000001415DAC60
};

// The registry singleton, zeroed at first use and destroyed at exit.
// 0x000000014131BF80
Registry_14131BF80* sub_000000014131BF80()
{
    static Registry_14131BF80 s_tRegistry;
    return &s_tRegistry;
}
