#include <emmintrin.h>

int sub_0000000140843FA0();   // 0x0000000140843FA0
int sub_0000000140078600();   // 0x0000000140078600

struct Name_1408584E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408584E0() : pData(nullptr), nSize(0) {}
};

struct Info_1408584E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408584E0 tName;                   // 0x08

    Info_1408584E0(int nType, int nSignature, Name_1408584E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

struct TypeDesc_140818D10;
typedef const TypeDesc_140818D10* (*GetTypeDesc_140818D10)();

struct TypeDesc_140818D10
{
    Info_1408584E0 tInfo;                   // 0x00
    int n18;                                // 0x18
    __m128i v20;                            // 0x20
    unsigned long long nSize;               // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    short n44;                              // 0x44
    void* p48;                              // 0x48
    int (*pfDefault)();                     // 0x50
    GetTypeDesc_140818D10 pfGetSelf;        // 0x58
    GetTypeDesc_140818D10 pfGetBase;        // 0x60
    void* p68;                              // 0x68
    __m128i v70;                            // 0x70
    __m128i v80;                            // 0x80
    void* p90;                              // 0x90

    TypeDesc_140818D10(unsigned long long nSizeIn, GetTypeDesc_140818D10 pfGet)
        : tInfo{ sub_0000000140843FA0(), sub_0000000140843FA0(), Name_1408584E0() }, n18(0), v20(_mm_setzero_si128()), nSize(nSizeIn), n38(0),
          n3C(0x10000), n40(0), n44(0), p48(nullptr), pfDefault(sub_0000000140078600), pfGetSelf(pfGet), pfGetBase(pfGet),
          p68(nullptr), v70(_mm_set1_epi32(0)), v80(_mm_setzero_si128()), p90(nullptr)
    {
    }
};

// Returns the type descriptor of a 0x250-byte type, built on first use.
// 0x0000000140818D10
const TypeDesc_140818D10* sub_0000000140818D10()
{
    static TypeDesc_140818D10 s_tDesc(0x250, sub_0000000140818D10);
    return &s_tDesc;
}
