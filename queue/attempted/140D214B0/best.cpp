struct Settings_140D214B0
{
    unsigned long long a00[16];         // 0x00
    int n80;                            // 0x80
    int n84;                            // 0x84
    int a88[8];                         // 0x88
    int nA8;                            // 0xA8
    int nAC;                            // 0xAC
    float fB0;                          // 0xB0
    float fB4;                          // 0xB4
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC
    int nC0;                            // 0xC0
    bool bC4;                           // 0xC4
    bool bC5;                           // 0xC5
    bool bC6;                           // 0xC6
    int nC8;                            // 0xC8
    bool bCC;                           // 0xCC
    void* pD0;                          // 0xD0
    unsigned long long aD8[4];          // 0xD8
    void* pF8;                          // 0xF8
    int n100;                           // 0x100
    int n104;                           // 0x104
    int n108;                           // 0x108
    int n10C;                           // 0x10C
    int n110;                           // 0x110
    int n114;                           // 0x114
    int n118;                           // 0x118
    int n11C;                           // 0x11C

    Settings_140D214B0();
};

// 0x0000000140D214B0
Settings_140D214B0::Settings_140D214B0()
    : a00(), n80(0), n84(12), a88{ 255, 255, 255, 255, 255, 255, 255, 255 }, nA8(0), nAC(0), fB0(1.0f), fB4(1.0f), nB8(0), nBC(0), nC0(-1), bC4(false), bC5(true),
      bC6(false), nC8(0), bCC(false), pD0(0), aD8(), pF8(0), n100(0), n104(200), n108(0), n10C(0), n110(0), n114(255), n118(0), n11C(0)
{
}
