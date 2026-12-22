struct Slot_1407D6FC0
{
    unsigned long long nCount;              // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    void* pFourth;                          // 0x20

    Slot_1407D6FC0() : pFirst(nullptr), pSecond(nullptr), pThird(nullptr), pFourth(nullptr) { nCount = 1; }
};

struct Slots_1407D6FC0
{
    Slot_1407D6FC0 aSlots[10];              // 0x00

    Slots_1407D6FC0();
};

// 0x00000001407D6FC0
Slots_1407D6FC0::Slots_1407D6FC0()
{
}
