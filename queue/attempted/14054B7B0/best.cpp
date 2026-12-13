struct Vec4_000000014054B7B0
{
    float fX, fY, fZ, fW;
};
extern const Vec4_000000014054B7B0 g_00000001416530B0;   // 0x00000001416530B0 (all zero)

// A settings record's constructor: every field set to its default.
struct Settings_000000014054B7B0
{
    void* p00;              // 0x00
    float f08;              // 0x08
    float f0C;              // 0x0C
    float f10;              // 0x10
    float f14;              // 0x14
    float f18;              // 0x18
    float f1C;              // 0x1C
    float f20;              // 0x20
    int n24;                // 0x24
    float f28;              // 0x28
    float f2C;              // 0x2C
    float f30;              // 0x30
    float f34;              // 0x34
    float f38;              // 0x38
    float f3C;              // 0x3C
    short n40;              // 0x40
    short n42;              // 0x42
    int n44;                // 0x44
    short n48;              // 0x48
    short n4A;              // 0x4A
    bool b4C;               // 0x4C
    bool b4D;               // 0x4D
    bool b4E;               // 0x4E
    bool b4F;               // 0x4F
    Vec4_000000014054B7B0 t50;  // 0x50
    Vec4_000000014054B7B0 t60;  // 0x60
    int n70;                // 0x70

    Settings_000000014054B7B0();
};

// 0x000000014054B7B0
Settings_000000014054B7B0::Settings_000000014054B7B0()
    : p00(nullptr), f08(0.6f), f0C(0.0f), f10(0.2f), f14(1.0f), f18(1.0f), f1C(1.0f), f20(0.0f), n24(0),
      f28(1.0f), f2C(0.0f), f30(0.328084f), f34(3.402823466e+38f), f38(10.0f), f3C(0.7f),
      n40(1), n42(-1), n44(0), n48(0), n4A(-1), b4C(false), b4D(true), b4E(false), b4F(true),
      t50(g_00000001416530B0), t60(g_00000001416530B0), n70(0)
{
}
