union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_140C06D10
{
    virtual void Destroy(unsigned int nFlags);
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_140C06D10
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_140C06D10()
    {
        Held_140C06D10* pHeld = tTagged.bHeap ? (Held_140C06D10*)(tTagged.nValue & ~1ull) : (Held_140C06D10*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// Eleven tagged slots, destroyed last to first.
struct Owner_140C06D10
{
    Slot_140C06D10 tSlot00;        // 0x000
    Slot_140C06D10 tSlot01;        // 0x028
    Slot_140C06D10 tSlot02;        // 0x050
    Slot_140C06D10 tSlot03;        // 0x078
    Slot_140C06D10 tSlot04;        // 0x0A0
    Slot_140C06D10 tSlot05;        // 0x0C8
    Slot_140C06D10 tSlot06;        // 0x0F0
    Slot_140C06D10 tSlot07;        // 0x118
    Slot_140C06D10 tSlot08;        // 0x140
    Slot_140C06D10 tSlot09;        // 0x168
    Slot_140C06D10 tSlot10;        // 0x190

    ~Owner_140C06D10();
};

// 0x0000000140C06D10
Owner_140C06D10::~Owner_140C06D10()
{
}
