// Clears a pool when any of its 1024 slots is in use: empties the in-use bitset, marks every index entry unused
// (0xFF), resets every slot to its default and zeroes two counters.
#include <cstring>

struct Slot_1405EAD40
{
    float aA[4] = { 0.0f, 0.0f, 0.0f, 191.0f };       // 0x00
    float aB[4] = { 191.0f, 191.0f, 191.0f, 1.0f };   // 0x10
    float fScale = 4.0f;                              // 0x20
    int nA = -1;                                      // 0x24
    int nB = -1;                                      // 0x28
    int nC = 0;                                       // 0x2C
};

struct Pool_1405EAD40
{
    char pad00000[0x10];
    Slot_1405EAD40 aSlots[1024];            // 0x00010
    unsigned long long aUsed[16];           // 0x0C010
    unsigned char aIndex[0x1000];           // 0x0C090
    char pad0D090[8];
    long long nCount;                       // 0x0D098
    char pad0D0A0[0x110A8 - 0xD0A0];
    int nNext;                              // 0x110A8

    bool Test(int nSlot) const
    {
        return (aUsed[(unsigned long long)(long long)nSlot >> 6] >> ((unsigned char)nSlot & 0x3F)) & 1;
    }

    void Clear();
};

// 0x00000001405EAD40
void Pool_1405EAD40::Clear()
{
    int nUsed = 0;
    for (unsigned int i = 0; i < 1024; ++i)
    {
        if (Test(i))
            ++nUsed;
    }
    if (nUsed > 0)
    {
        memset(aUsed, 0, sizeof(aUsed));
        memset(aIndex, -1, sizeof(aIndex));
        aSlots[0] = Slot_1405EAD40();
        for (int i = 1; i < 1024; ++i)
            aSlots[i] = aSlots[i - 1];
        nCount = 0;
        nNext = 0;
    }
}
