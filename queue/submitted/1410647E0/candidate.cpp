// Constructor: header fields, two arrays of ten 16-byte slots (each built by the slot's own constructor) and
// cleared tail members.
struct Slot_1404BB790
{
    char pad0[0x10];

    Slot_1404BB790();   // 0x00000001400B0F20
};

struct Pair_1410647E0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    Pair_1410647E0() : p00(0), n08(0) {}
};

struct Header_1410647E0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50

    Header_1410647E0()
    {
        n00 = 1;
        p08 = 0;
        p10 = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        p38 = 0;
        p40 = 0;
        p48 = 0;
        p50 = 0;
        n04 = 2;
    }
};

struct Object_1410647E0
{
    Header_1410647E0 tHeader;               // 0x000
    Slot_1404BB790 aSlots058[10];           // 0x058
    Slot_1404BB790 aSlots0F8[10];           // 0x0F8
    int n198;                               // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    Pair_1410647E0 aPairs1B0[4];            // 0x1B0

    Object_1410647E0();
};

// 0x00000001410647E0
Object_1410647E0::Object_1410647E0()
    : n198(2), p1A0(0), p1A8(0)
{
}
