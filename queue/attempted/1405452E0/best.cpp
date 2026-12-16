struct Pair_1405452E0
{
    unsigned long long nFirst;              // 0x00
    unsigned long long nSecond;             // 0x08
};

typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    unsigned long long m128i_u64[2];
} __m128i;

extern "C" __m128i _mm_setzero_si128(void);

struct Desc_1405452E0;

typedef Desc_1405452E0* (*GetDesc_1405452E0)();

int sub_0000000140548300();   // 0x0000000140548300
int sub_0000000140087430();   // 0x0000000140087430
Desc_1405452E0* sub_00000001405452E0();

inline Pair_1405452E0 MakePair_1405452E0()
{
    Pair_1405452E0 tPair = {};
    return tPair;
}

struct Desc_1405452E0
{
    int nTypeId;                                       // 0x00
    int nTypeId2;                                      // 0x04
    Pair_1405452E0 tPair = MakePair_1405452E0();       // 0x08
    int nCount = 0;                                    // 0x18
    __m128i tBlock20 = _mm_setzero_si128();             // 0x20
    unsigned long long nAlign = 4;                     // 0x30
    unsigned long long nFlags = 0x10000;               // 0x38
    int nValue40 = 0;                                  // 0x40
    short nValue44 = 0;                                // 0x44
    void* pValue48 = nullptr;                          // 0x48
    int (*pfnDefault)() = sub_0000000140087430;        // 0x50
    GetDesc_1405452E0 pfnGet = sub_00000001405452E0;   // 0x58
    GetDesc_1405452E0 pfnGet2 = sub_00000001405452E0;  // 0x60
    void* pValue68 = nullptr;                          // 0x68
    __m128i tBlock70 = _mm_setzero_si128();             // 0x70
    __m128i tBlock80 = _mm_setzero_si128();             // 0x80
    void* pValue90 = nullptr;                          // 0x90

    __forceinline Desc_1405452E0(int nId2, int nId) : nTypeId(nId), nTypeId2(nId2) {}
};

// Returns the type description, built on first use.
// 0x00000001405452E0
Desc_1405452E0* sub_00000001405452E0()
{
    static Desc_1405452E0 s_tDesc(sub_0000000140548300(), sub_0000000140548300());
    return &s_tDesc;
}
