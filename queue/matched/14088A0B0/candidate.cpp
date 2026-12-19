#include <emmintrin.h>

int sub_00000001408B53A0();   // 0x00000001408B53A0
int sub_0000000140087430();   // 0x0000000140087430

struct Name_1408C9B90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C9B90() : pData(nullptr), nSize(0) {}
};

struct Info_1408C9B90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C9B90 tName;                   // 0x08

    Info_1408C9B90(int nType, int nSignature, Name_1408C9B90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

struct TypeDesc_14088A0B0;
typedef const TypeDesc_14088A0B0* (*GetTypeDesc_14088A0B0)();

struct TypeDesc_14088A0B0
{
    Info_1408C9B90 tInfo;                   // 0x00
    int n18;                                // 0x18
    __m128i v20;                            // 0x20
    unsigned long long nSize;               // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    short n44;                              // 0x44
    void* p48;                              // 0x48
    int (*pfDefault)();                     // 0x50
    GetTypeDesc_14088A0B0 pfGetSelf;        // 0x58
    GetTypeDesc_14088A0B0 pfGetBase;        // 0x60
    void* p68;                              // 0x68
    __m128i v70;                            // 0x70
    __m128i v80;                            // 0x80
    void* p90;                              // 0x90

    TypeDesc_14088A0B0(unsigned long long nSizeIn, GetTypeDesc_14088A0B0 pfGet)
        : tInfo{ sub_00000001408B53A0(), sub_00000001408B53A0(), Name_1408C9B90() }, n18(0), v20(_mm_setzero_si128()), nSize(nSizeIn), n38(0),
          n3C(0x10000), n40(0), n44(0), p48(nullptr), pfDefault(sub_0000000140087430), pfGetSelf(pfGet), pfGetBase(pfGet),
          p68(nullptr), v70(_mm_set1_epi32(0)), v80(_mm_setzero_si128()), p90(nullptr)
    {
    }
};

// Returns the type descriptor of a 0x250-byte type, built on first use.
// 0x000000014088A0B0
const TypeDesc_14088A0B0* sub_000000014088A0B0()
{
    static TypeDesc_14088A0B0 s_tDesc(0x250, sub_000000014088A0B0);
    return &s_tDesc;
}
