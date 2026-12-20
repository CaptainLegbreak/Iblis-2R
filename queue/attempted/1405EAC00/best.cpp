// Clears a pool when any of its 1024 slots is in use: empties the in-use bitset, marks every index entry unused
// (0xFF), resets every slot to its default and zeroes two counters.
#include <cstring>

struct Key_1405EAC00
{
    long long nA = 0;           // 0x00
    int nB = 0;                 // 0x08
    short nC = 0;               // 0x0C
};

struct Slot_1405EAC00
{
    long long a00[6] = {};      // 0x00
    Key_1405EAC00 tKey;         // 0x30
    long long a40[6] = {};      // 0x40
};

struct Pool_1405EAC00
{
    char pad00000[0x10];
    Slot_1405EAC00 aSlots[1024];            // 0x00010
    unsigned long long aUsed[16];           // 0x1C010
    unsigned char aIndex[0x1000];           // 0x1C090
    char pad1D090[8];
    long long nCount;                       // 0x1D098
    char pad1D0A0[0x210A8 - 0x1D0A0];
    int nNext;                              // 0x210A8

    bool Test(int nSlot) const
    {
        return (aUsed[(unsigned long long)(long long)nSlot >> 6] >> ((unsigned char)nSlot & 0x3F)) & 1;
    }

    void Clear();
};

// 0x00000001405EAC00
void Pool_1405EAC00::Clear()
{
    int nUsed = 0;
    for (int i = 0; i < 1024; ++i)
    {
        if (Test(i))
            ++nUsed;
    }
    if (nUsed > 0)
    {
        memset(aUsed, 0, sizeof(aUsed));
        memset(aIndex, 0xFF, sizeof(aIndex));
        for (int i = 0; i < 1024; ++i)
            aSlots[i] = Slot_1405EAC00();
        nCount = 0;
        nNext = 0;
    }
}
