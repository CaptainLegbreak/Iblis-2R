extern float g_00000001426219F0;   // 0x00000001426219F0
extern float g_0000000142068548;   // 0x0000000142068548
extern void* g_00000001417BBEF0[];   // 0x00000001417BBEF0

struct Vec4_1410449D0
{
    float x, y, z, w;
};

struct Base_1410449D0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10

    Base_1410449D0() : p08(0), n10(1) {}
};

struct Object_1410449D0 : Base_1410449D0
{
    Object_1410449D0();

    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    Vec4_1410449D0 tFirst;                  // 0x48
    Vec4_1410449D0 tSecond;                 // 0x58
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    volatile int n7C;                                // 0x7C
};

// 0x00000001410449D0
Object_1410449D0::Object_1410449D0()
    : p18(0), p20(0), p28(0), p30(0), p38(0), p40(0)
{
    pVtbl = g_00000001417BBEF0;
    const float fFirst = g_00000001426219F0;
    tFirst.x = fFirst;
    tFirst.y = fFirst;
    tFirst.z = fFirst;
    tFirst.w = fFirst;
    const float fSecond = g_0000000142068548;
    tSecond.x = fSecond;
    tSecond.y = fSecond;
    tSecond.z = fSecond;
    tSecond.w = fSecond;
    p68 = 0;
    p70 = 0;
    n78 = 0;
    n7C = 0;
}
