class sub_00000001407E3970
{
public:
    sub_00000001407E3970();   // 0x00000001407E3970

    long long m_nValue;                   // +0x00
};

struct Pair_140F69940
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Pair_140F69940() : p0(nullptr), p8(nullptr) {}
};

struct Object_140F69940
{
    int n00;                                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    int n50;                                // 0x50
    void* p58;                              // 0x58
    Pair_140F69940* pPair;                  // 0x60
    sub_00000001407E3970 a68[2];            // 0x68
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    Pair_140F69940 tPair;                   // 0x88

    Object_140F69940();
};

// 0x0000000140F69940
Object_140F69940::Object_140F69940()
    : n00(0), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr), p38(nullptr), p40(nullptr), p48(nullptr), n50(0), p58(nullptr), pPair(&tPair), p78(nullptr), p80(nullptr)
{
}
