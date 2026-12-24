extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Settings_1405B07D0
{
    void* p00;                          // 0x00
    float f08;                          // 0x08
    float f0C;                          // 0x0C
    float f10;                          // 0x10
    float f14;                          // 0x14
    float f18;                          // 0x18
    float f1C;                          // 0x1C
    float f20;                          // 0x20
    int n24;                            // 0x24
    float f28;                          // 0x28
    float f2C;                          // 0x2C
    float f30;                          // 0x30
    float f34;                          // 0x34
    float f38;                          // 0x38
    float f3C;                          // 0x3C
    unsigned short n40;                 // 0x40
    unsigned short n42;                 // 0x42
    unsigned int n44;                   // 0x44
    unsigned int n48;                   // 0x48
    unsigned int n4C;                   // 0x4C
    void* p50;                          // 0x50
    int n58;                            // 0x58
    char a5C[0xA4];                     // 0x5C

    Settings_1405B07D0(void* pSource);
};

void sub_00000001405B0900(Settings_1405B07D0* pSettings, void* pSource);   // 0x00000001405B0900

// 0x00000001405B07D0
Settings_1405B07D0::Settings_1405B07D0(void* pSource)
{
    n42 = 0;
    memset(a5C, 0, sizeof(a5C));
    p00 = nullptr;
    f08 = 0.6f;
    f0C = 0.0f;
    f10 = 0.2f;
    f14 = 1.0f;
    f18 = 1.0f;
    f1C = 1.0f;
    f20 = 0.0f;
    n24 = 0;
    f28 = 1.0f;
    f2C = 0.0f;
    f30 = 0.328084f;
    f34 = 3.402823466e+38f;
    f38 = 10.0f;
    f3C = 0.7f;
    n40 = 1;
    n42 = 0xFFFF;
    n44 = 0;
    n48 = 0xFFFF0000;
    n4C = 0xFF000100;
    p50 = nullptr;
    n58 = 0;
    sub_00000001405B0900(this, pSource);
}
