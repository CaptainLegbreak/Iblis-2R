// Returns 0 when the id belongs to one of the four slots, else the not-found error code.

struct Slot
{
    int nId;
    unsigned char pad4[0x2404];
};

extern Slot g_0000000141D4AE10[4];   // 0x0000000141D4AE10

// 0x000000014153EDF0
long sub_000000014153EDF0(int nId)
{
    if (nId > 0)
    {
        for (int nSlot = 0; nSlot < 4; ++nSlot)
        {
            if (g_0000000141D4AE10[nSlot].nId == nId)
            {
                return 0;
            }
        }
    }
    return 0x80010002;
}
