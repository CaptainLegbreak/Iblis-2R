struct Unk1408DF570Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50

struct Unk1408DF570
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    Unk1408DF570Quat tRotation;             // 0x2C

    Unk1408DF570();
};

// 0x00000001408DF570
Unk1408DF570::Unk1408DF570()
{
    p20 = nullptr;
    n28 = 0;
    p00 = nullptr;
    p08 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    tRotation = g_0000000141C48F50;
}
