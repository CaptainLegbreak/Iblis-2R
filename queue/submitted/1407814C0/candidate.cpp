struct Slot_1407814C0
{
    Slot_1407814C0();   // 0x000000014078FBD0
    char _unk0x00[0x28];
};

struct Object_1407814C0;
void sub_0000000140781520(Object_1407814C0* pThis);   // 0x0000000140781520

struct Object_1407814C0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    char _unk0x20[0x10];
    Slot_1407814C0 aSlots[4];   // 0x30
    Object_1407814C0();
};

// 0x00000001407814C0
Object_1407814C0::Object_1407814C0() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr)
{
    sub_0000000140781520(this);
}
