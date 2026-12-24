struct Stats_14088C970
{
    int nCount;      // 0x00
    int nTotal;      // 0x04
    char _unk0x08[0xD8];
};
extern Stats_14088C970 g_0000000141C1C518[];   // 0x0000000141C1C518
extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0

struct Counter_14088C970
{
    char _unk0x00[0x10];
    int nTotal;              // 0x10
    unsigned char nMode;     // 0x14
    char _unk0x15[0x7];
    int nCount;              // 0x1C
};

// 0x000000014088C970
void sub_000000014088C970(Counter_14088C970* pThis, unsigned int nValue)
{
    switch (pThis->nMode)
    {
    case 0:
        nValue *= 1;   // non-original: keeps case 0 as its own label so the jump table spans 0..5
        break;
    case 1:
        nValue /= 2;
        break;
    case 2:
        --nValue;
        break;
    case 3:
        nValue /= 3;
        break;
    case 4:
        nValue -= 2;
        break;
    case 5:
        nValue += 0;   // non-original: as case 0
        break;
    }
    Stats_14088C970* pStats = &g_0000000141C1C518[g_0000000141C1C7A0];
    ++pStats->nCount;
    pStats->nTotal += nValue;
    ++pThis->nCount;
    pThis->nTotal += nValue;
}
