struct Array_0000000140979B00
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;

    Array_0000000140979B00() : pData(nullptr), nCount(0), nCapacity(0), bFlag(0) {}
};
struct Array_0000000140979A90
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;

    Array_0000000140979A90() : pData(nullptr), nCount(0), nCapacity(0), bFlag(0) {}
};
struct Array_000000014091ACE0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;

    Array_000000014091ACE0() : pData(nullptr), nCount(0), nCapacity(0), bFlag(0) {}
};
void sub_00000001409799A0(Array_0000000140979B00* pThis, unsigned long long nCount);   // 0x00000001409799A0
void sub_0000000140979700(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979700
void sub_0000000140979630(Array_0000000140979A90* pThis, unsigned long long nCount);   // 0x0000000140979630
void sub_0000000140979590(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979590
void sub_0000000140979010(Array_000000014091ACE0* self, unsigned long long count);   // 0x0000000140979010

#pragma pack(push, 1)
struct Obj14051F060
{
    int n0;
    int n4;

    Obj14051F060();   // 0x000000014051F060
    // iblis: differs the initialiser is this class's constructor: it returns its argument
};
#pragma pack(pop)

struct Blend_14097B050
{
    unsigned char b0;                           // 0x00
    unsigned char b1;                           // 0x01
    Obj14051F060 aTargets[8];               // 0x02

    Blend_14097B050() : b0(0), b1(0) {} 
};
#pragma pack()
struct Raster_14097B050
{
    unsigned char b00;                          // 0x00
    unsigned char b01;                          // 0x01
    unsigned char b02;                          // 0x02
    int n04;                                    // 0x04
    int n08;                                    // 0x08
    int n0C;                                    // 0x0C
    unsigned char b10;

    Raster_14097B050() : b00(0), b01(2), b02(1), n04(0), n08(0), n0C(0), b10(0) {}
};
struct Depth_14097B050
{
    unsigned char b00;
    unsigned char b01;
    unsigned char b02;
    unsigned char b03;
    unsigned int n04;
    unsigned int n08;

    Depth_14097B050() : b00(1), b01(1), b02(4), b03(0), n04(0x7FFFF00), n08(0x7000000) {}
};
struct Last_14097B050
{
    int n0;
    int n4;
};

struct Pipeline_14097B050
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    int n20;                                    // 0x20
    Array_0000000140979B00 a28;                 // 0x28
    void* p40;                                  // 0x40
    Array_0000000140979A90 a48;                 // 0x48
    void* p60;                                  // 0x60
    Array_0000000140979A90 a68;                 // 0x68
    void* p80;                                  // 0x80
    Array_0000000140979A90 a88;                 // 0x88
    void* pA0;                                  // 0xA0
    Array_000000014091ACE0 aA8;                 // 0xA8
    Blend_14097B050 tBlend;                     // 0xC0
    Raster_14097B050 tRaster;                   // 0x104
    Depth_14097B050 tDepth;                     // 0x118
    int n124;                                   // 0x124
    int n128;                                   // 0x128

    Pipeline_14097B050();
};

// 0x000000014097B050
Pipeline_14097B050::Pipeline_14097B050() : p00(nullptr), p10(nullptr), p18(nullptr), n20(0), n124(0x3000000), n128(0)
{
    sub_00000001409799A0(&a28, 4);
    sub_0000000140979700(&a48, 4);
    sub_0000000140979630(&a68, 4);
    sub_0000000140979590(&a88, 4);
    sub_0000000140979010(&aA8, 4);
}
