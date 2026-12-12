struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Unk140950E60
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    Unk140950E60Quat tRotation;             // 0x2C

    Unk140950E60();
};

// 0x0000000140950E60
Unk140950E60::Unk140950E60()
{
    p20 = nullptr;
    n28 = 0;
    p00 = nullptr;
    p08 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    tRotation = g_0000000141D38130;
}
