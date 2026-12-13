struct Slot_140C1BBE0
{
    Slot_140C1BBE0();   // 0x0000000140C1BC50
    char aData[0xF0];
};

struct Table_140C1BBE0
{
    void* p00;              // 0x00
    int n08;                // 0x08
    long long n10;          // 0x10
    void* p18;              // 0x18
    void* p20;              // 0x20
    void* p28;              // 0x28
    short n30;              // 0x30
    char aPad32[6];
    bool b38;               // 0x38
    char aPad39[0xF];
    bool b48;               // 0x48
    char aPad49[7];
    Slot_140C1BBE0 aSlots[120];   // 0x50

    Table_140C1BBE0();
};

// 0x0000000140C1BBE0
Table_140C1BBE0::Table_140C1BBE0()
    : p00(nullptr), n08(0), n10(-1), p18(nullptr), p20(nullptr), p28(nullptr), n30(0), b38(false), b48(false)
{
}
