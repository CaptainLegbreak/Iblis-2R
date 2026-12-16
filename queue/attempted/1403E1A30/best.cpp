struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned char pad0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct MonsterStats
{
    unsigned char pad0x000[0x104];
    unsigned char aFlagBits[1];             // 0x104
};
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50

struct Entry_141733660
{
    int nAlways;                            // 0x00
    int nNever;                             // 0x04
    int nByMonStats;                        // 0x08
};

extern Entry_141733660 g_0000000141733660[16];   // 0x0000000141733660
extern int g_000000014165ABB0[];                 // 0x000000014165ABB0

// 0x00000001403E1A30
int sub_00000001403E1A30(D2UnitStrc* pUnit, int nIndex)
{
    if (!pUnit || nIndex >= 16)
        return 0;

    Entry_141733660* pEntry = &g_0000000141733660[nIndex];
    if (pEntry->nAlways)
        return 1;

    if (pEntry->nNever || !pEntry->nByMonStats)
        return 0;

    MonsterStats* pStats = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
    if (!pStats)
        return 0;

    return pStats->aFlagBits[nIndex >> 3] & g_000000014165ABB0[nIndex & 7];
}
