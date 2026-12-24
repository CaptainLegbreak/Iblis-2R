struct Slot_140765EA0
{
    unsigned long long nCount;              // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
    void* pFourth;                          // 0x20

    Slot_140765EA0() : pFirst(nullptr), pSecond(nullptr), pThird(nullptr), pFourth(nullptr) { nCount = 1; }
};

struct Slots_140765EA0
{
    Slot_140765EA0 aSlots[10];              // 0x00

    Slots_140765EA0();
};

// 0x0000000140765EA0
Slots_140765EA0::Slots_140765EA0()
{
}
