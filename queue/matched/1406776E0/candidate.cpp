#include <emmintrin.h>

// Returns a lazily built static descriptor: two type ids, an empty name, default settings and a callback set that
// points back at this getter.

int sub_000000014052B640();   // 0x000000014052B640
int sub_0000000140078600();   // 0x0000000140078600

struct Name_1406776E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Name_1406776E0() : pData(nullptr), nSize(0) {}
};

struct Descriptor_1406776E0;
Descriptor_1406776E0* sub_00000001406776E0();

struct Descriptor_1406776E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406776E0 tName;                   // 0x08
    int nUnk18;                             // 0x18
    __m128i aUnk20;                        // 0x20
    long long nUnk30;                       // 0x30
    int nUnk38;                             // 0x38
    int nUnk3C;                             // 0x3C
    int nUnk40;                             // 0x40
    short nUnk44;                           // 0x44
    void* pUnk48;                           // 0x48
    void* pfManager;                        // 0x50
    void* pfGetter;                         // 0x58
    void* pfGetter2;                        // 0x60
    void* pUnk68;                           // 0x68
    __m128i aUnk70;                        // 0x70
    __m128i aUnk80;                        // 0x80
    void* pUnk90;                           // 0x90

    __forceinline Descriptor_1406776E0(int nType, int nSignature, Name_1406776E0 tNameIn)
        : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn), nUnk18(0), aUnk20(_mm_setzero_si128()), nUnk30(8), nUnk38(0),
          nUnk3C(0x10000), nUnk40(0), nUnk44(0), pUnk48(nullptr), pfManager((void*)&sub_0000000140078600),
          pfGetter((void*)&sub_00000001406776E0), pfGetter2((void*)&sub_00000001406776E0), pUnk68(nullptr), aUnk70(_mm_set1_epi32(0)),
          aUnk80(_mm_setzero_si128()), pUnk90(nullptr)
    {
    }
};

// 0x00000001406776E0
Descriptor_1406776E0* sub_00000001406776E0()
{
    static Descriptor_1406776E0 s_tDescriptor{sub_000000014052B640(), sub_000000014052B640(), Name_1406776E0()};
    return &s_tDescriptor;
}
