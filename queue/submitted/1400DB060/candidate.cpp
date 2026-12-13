#pragma pack(push, 4)
struct Slot_1400DB060
{
    Slot_1400DB060();   // 0x00000001400DB040

    void Reset()
    {
        n0 = -1;
        b9 = false;
        b8 = false;
        nC = 0;
        n10 = 0;
    }

    long long n0;                               // 0x00
    bool b8;                                    // 0x08
    bool b9;                                    // 0x09
    short wA;                                   // 0x0A
    int nC;                                     // 0x0C
    int n10;                                    // 0x10
};
#pragma pack(pop)

struct sub_00000001400DB060_Object
{
    sub_00000001400DB060_Object();

    Slot_1400DB060 aSlots[2];                   // 0x00
};

// Constructs both slots, then resets each one.
// 0x00000001400DB060
sub_00000001400DB060_Object::sub_00000001400DB060_Object()
{
    for (Slot_1400DB060* pSlot = aSlots; pSlot != aSlots + 2; ++pSlot)
        pSlot->Reset();
}
