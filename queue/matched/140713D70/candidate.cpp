struct Slot_140713D70
{
    Slot_140713D70();   // 0x000000014071E600
    char _unk0x00[0x28];
};

struct Table_140713DD0;

struct Table_140713DD0
{
    void Init();   // 0x0000000140713DD0
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    char _unk0x20[0x10];
    Slot_140713D70 aSlots[4];   // 0x30
    Table_140713DD0();
};

// 0x0000000140713D70
Table_140713DD0::Table_140713DD0() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr)
{
    this->Init();
}
