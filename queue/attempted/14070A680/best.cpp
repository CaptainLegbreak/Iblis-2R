#include <new>

// The same string, constructed size first.
struct InlineString2_14070A680
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0xA0];

    InlineString2_14070A680()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = '\0';
        nCapacity = 0x800000000000009AULL;
    }
};

// A string with N bytes of storage of its own; the top bit of the capacity word says it is using that storage.
template <unsigned long long N>
struct InlineString_14070A680
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[N];

    InlineString_14070A680()
    {
        pData = aBuffer;
        nSize = 0;
        *pData = '\0';
        nCapacity = 0x8000000000000000ULL | (N == 0xA0 ? 0x9A : N - 1);
    }
};

#include <xmmintrin.h>

// The identity matrix's rows.
extern const __m128 g_00000001416A9550;   // 0x00000001416A9550
extern const __m128 g_00000001416A9560;   // 0x00000001416A9560
extern const __m128 g_00000001416A9570;   // 0x00000001416A9570
extern const __m128 g_00000001416A9580;   // 0x00000001416A9580

struct Matrix4_14070A680
{
    __m128 aRows[4];
    Matrix4_14070A680()
    {
        _mm_storeu_ps((float*)&aRows[0], g_00000001416A9550);
        _mm_storeu_ps((float*)&aRows[1], g_00000001416A9560);
        _mm_storeu_ps((float*)&aRows[2], g_00000001416A9570);
        _mm_storeu_ps((float*)&aRows[3], g_00000001416A9580);
    }
};

struct Record_14070A680
{
    unsigned long long nUnknown000;             // 0x000
    InlineString_14070A680<0xA0> sString008;    // 0x008
    InlineString_14070A680<0x40> sString0C0;    // 0x0C0
    InlineString_14070A680<0x40> sString118;    // 0x118
    Matrix4_14070A680 tTransform;               // 0x170
    InlineString2_14070A680 sString1B0;       // 0x1B0
    void* p268 = nullptr;                       // 0x268
    void* p270 = nullptr;                       // 0x270
    void* p278 = nullptr;                       // 0x278
    void* p280 = nullptr;                       // 0x280
    bool b288 = false;                          // 0x288
};

// Value-initialises a record in place.
// 0x000000014070A680
void sub_000000014070A680(void* pUnused, Record_14070A680* pRecord)
{
    new (pRecord) Record_14070A680();
}
