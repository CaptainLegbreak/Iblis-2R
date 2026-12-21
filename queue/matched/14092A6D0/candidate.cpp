// Constructor: zeroed header with two -1 indices, the embedded state object (0x140932020), four slots, a scale of 1.0
// and the zeroed tail (one flag set).
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Object_140932020
{
    char aData[0x140];
    Object_140932020();   // 0x0000000140932020
};

struct Slot_14092A6D0
{
    void* aData[2];
    Slot_14092A6D0() { sub_00000001403264A0(this); }
};

struct Transform_14092A6D0
{
    Slot_14092A6D0 aSlots[4];           // 0x00
    float fScale;                       // 0x40
    char pad44[4];
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    void* p58;                          // 0x58
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    void* p70;                          // 0x70

    Transform_14092A6D0() : fScale(1.0f), p48(0), p50(0), p58(0), p60(0), p68(0), p70(0) {}
};

struct Record_14092A6D0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    int n10;                            // 0x10
    char pad14[0x0C];
    void* p20;                          // 0x20
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    bool b30;                           // 0x30
    char pad31[7];
    bool b38;                           // 0x38
    char pad39[7];
    Object_140932020 tState;            // 0x40
    Transform_14092A6D0 tTransform;     // 0x180
    bool b1F8;                          // 0x1F8
    char pad1F9[7];
    void* p200;                         // 0x200
    void* p208;                         // 0x208
    void* p210;                         // 0x210
    void* p218;                         // 0x218
    void* p220;                         // 0x220
    int n228;                           // 0x228
    char pad22C[4];
    void* p230;                         // 0x230
    void* p238;                         // 0x238
    bool b240;                          // 0x240
    char pad241[7];
    bool b248;                          // 0x248
    char pad249[7];
    void* p250;                         // 0x250

    Record_14092A6D0();
};

// 0x000000014092A6D0
Record_14092A6D0::Record_14092A6D0()
    : p00(0), p08(0), n10(-1), p20(0), n28(0), n2C(-1), b30(false), b38(false),
      b1F8(false),
      p200(0), p208(0), p210(0), p218(0), p220(0), n228(0), p230(0), p238(0), b240(true), b248(false), p250(0)
{
}
