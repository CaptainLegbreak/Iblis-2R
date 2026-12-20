union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1404EE830
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_1404EE830
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_1404EE830()
    {
        Held_1404EE830* pHeld = tTagged.bHeap ? (Held_1404EE830*)(tTagged.nValue & ~1ull) : (Held_1404EE830*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// Twelve tagged slots, destroyed last to first.
struct Owner_1404EE830
{
    Slot_1404EE830 tSlot00;        // 0x000
    Slot_1404EE830 tSlot01;        // 0x028
    Slot_1404EE830 tSlot02;        // 0x050
    Slot_1404EE830 tSlot03;        // 0x078
    Slot_1404EE830 tSlot04;        // 0x0A0
    Slot_1404EE830 tSlot05;        // 0x0C8
    Slot_1404EE830 tSlot06;        // 0x0F0
    Slot_1404EE830 tSlot07;        // 0x118
    Slot_1404EE830 tSlot08;        // 0x140
    Slot_1404EE830 tSlot09;        // 0x168
    Slot_1404EE830 tSlot10;        // 0x190
    Slot_1404EE830 tSlot11;        // 0x1B8

    ~Owner_1404EE830();
};

// 0x00000001404EE830
Owner_1404EE830::~Owner_1404EE830()
{
}
