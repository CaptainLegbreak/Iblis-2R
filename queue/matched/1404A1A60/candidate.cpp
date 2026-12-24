union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1404A1A60
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_1404A1A60
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_1404A1A60()
    {
        Held_1404A1A60* pHeld = tTagged.bHeap ? (Held_1404A1A60*)(tTagged.nValue & ~1ull) : (Held_1404A1A60*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// Twelve tagged slots, destroyed last to first.
struct Owner_1404A1A60
{
    Slot_1404A1A60 tSlot00;        // 0x000
    Slot_1404A1A60 tSlot01;        // 0x028
    Slot_1404A1A60 tSlot02;        // 0x050
    Slot_1404A1A60 tSlot03;        // 0x078
    Slot_1404A1A60 tSlot04;        // 0x0A0
    Slot_1404A1A60 tSlot05;        // 0x0C8
    Slot_1404A1A60 tSlot06;        // 0x0F0
    Slot_1404A1A60 tSlot07;        // 0x118
    Slot_1404A1A60 tSlot08;        // 0x140
    Slot_1404A1A60 tSlot09;        // 0x168
    Slot_1404A1A60 tSlot10;        // 0x190
    Slot_1404A1A60 tSlot11;        // 0x1B8

    ~Owner_1404A1A60();
};

// 0x00000001404A1A60
Owner_1404A1A60::~Owner_1404A1A60()
{
}
