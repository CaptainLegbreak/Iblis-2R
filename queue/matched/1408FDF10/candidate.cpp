struct Stats_1408FDF10
{
    int nCount;      // 0x00
    int nTotal;      // 0x04
    char _unk0x08[0xD8];
};
extern Stats_1408FDF10 g_0000000141D0B6E8[];   // 0x0000000141D0B6E8
extern unsigned int g_0000000141D0B970;   // 0x0000000141D0B970

struct Counter_1408FDF10
{
    char _unk0x00[0x10];
    int nTotal;              // 0x10
    unsigned char nMode;     // 0x14
    char _unk0x15[0x7];
    int nCount;              // 0x1C
};

// 0x00000001408FDF10
void sub_00000001408FDF10(Counter_1408FDF10* pThis, unsigned int nValue)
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
    Stats_1408FDF10* pStats = &g_0000000141D0B6E8[g_0000000141D0B970];
    ++pStats->nCount;
    pStats->nTotal += nValue;
    ++pThis->nCount;
    pThis->nTotal += nValue;
}
