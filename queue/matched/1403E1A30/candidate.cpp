// Full primaryMonsterMode1360 source identity, canonical linked-record/rule-table prototypes and actual flags104 extent copied matchedInitMode3E5120.
// Earlier inferred array[1] fixed to proven24-byte field so source mode8..15 does not index out of bounds.
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned char pad0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct Linked_14006CB50
{
    unsigned char pad0x000[0x104];
    unsigned char aFlagBits[0x24];             // 0x104
};
Linked_14006CB50* sub_000000014006CB50(unsigned char, int); // 0x14006CB50

struct SlotRule_1403E5120
{
    int nAlways;                            // 0x00
    int nNever;                             // 0x04
    int nByMonStats;                        // 0x08
};

extern SlotRule_1403E5120 g_0000000141733660[];   // 0x0000000141733660
extern int g_dwBitMasks[];                 // 0x000000014165ABB0

// 0x00000001403E1A30
int sub_00000001403E1A30(D2UnitStrc* pUnit, int nIndex)
{
    if (!pUnit || nIndex >= 16)
        return 0;

    SlotRule_1403E5120* pEntry = &g_0000000141733660[nIndex];
    if (pEntry->nAlways)
        return 1;

    if (pEntry->nNever || !pEntry->nByMonStats)
        return 0;

    Linked_14006CB50* pStats = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
    if (!pStats)
        return 0;

    return pStats->aFlagBits[nIndex >> 3] & g_dwBitMasks[nIndex & 7];
}
