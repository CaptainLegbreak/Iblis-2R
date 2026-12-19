#include <emmintrin.h>

int sub_00000001408F4350();   // 0x00000001408F4350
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

struct TypeDesc_1408E7130;
typedef const TypeDesc_1408E7130* (*GetTypeDesc_1408E7130)();

struct TypeDesc_1408E7130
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
    GetTypeDesc_1408E7130 pfGetSelf;        // 0x58
    GetTypeDesc_1408E7130 pfGetBase;        // 0x60
    void* p68;                              // 0x68
    __m128i v70;                            // 0x70
    __m128i v80;                            // 0x80
    void* p90;                              // 0x90

    TypeDesc_1408E7130(unsigned long long nSizeIn, GetTypeDesc_1408E7130 pfGet)
        : tInfo{ sub_00000001408F4350(), sub_00000001408F4350(), Name_1408C9B90() }, n18(0), v20(_mm_setzero_si128()), nSize(nSizeIn), n38(0),
          n3C(0x10000), n40(0), n44(0), p48(nullptr), pfDefault(sub_0000000140087430), pfGetSelf(pfGet), pfGetBase(pfGet),
          p68(nullptr), v70(_mm_set1_epi32(0)), v80(_mm_setzero_si128()), p90(nullptr)
    {
    }
};

// Returns the type descriptor of a 0x30-byte type, built on first use.
// 0x00000001408E7130
const TypeDesc_1408E7130* sub_00000001408E7130()
{
    static TypeDesc_1408E7130 s_tDesc(0x30, sub_00000001408E7130);
    return &s_tDesc;
}
