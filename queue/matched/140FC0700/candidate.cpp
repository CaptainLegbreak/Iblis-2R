extern float g_0000000142531E90;   // 0x0000000142531E90
extern float g_0000000141F78F58;   // 0x0000000141F78F58
extern void* g_00000001416CE8E0[];   // 0x00000001416CE8E0

struct Vec4_140FC0700
{
    float x, y, z, w;
};

struct Base_140FC0700
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10

    Base_140FC0700() : p08(0), n10(1) {}
};

struct Object_140FC0700 : Base_140FC0700
{
    Object_140FC0700();

    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    Vec4_140FC0700 tFirst;                  // 0x48
    Vec4_140FC0700 tSecond;                 // 0x58
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    volatile int n7C;                                // 0x7C
};

// 0x0000000140FC0700
Object_140FC0700::Object_140FC0700()
    : p18(0), p20(0), p28(0), p30(0), p38(0), p40(0)
{
    pVtbl = g_00000001416CE8E0;
    const float fFirst = g_0000000142531E90;
    tFirst.x = fFirst;
    tFirst.y = fFirst;
    tFirst.z = fFirst;
    tFirst.w = fFirst;
    const float fSecond = g_0000000141F78F58;
    tSecond.x = fSecond;
    tSecond.y = fSecond;
    tSecond.z = fSecond;
    tSecond.w = fSecond;
    p68 = 0;
    p70 = 0;
    n78 = 0;
    n7C = 0;
}
