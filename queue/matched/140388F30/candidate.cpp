// Full primaryMonsterMode1360 source identity, canonical linked-record/rule-table prototypes and actual flags104 extent copied matchedInitMode3E5120.
// Earlier inferred array[1] fixed to proven24-byte field so source mode8..15 does not index out of bounds.
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned char pad0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct Linked_140067150
{
    unsigned char pad0x000[0x104];
    unsigned char aFlagBits[0x24];             // 0x104
};
Linked_140067150* sub_0000000140067150(unsigned char, int); // 0x140067150

struct SlotRule_14038CB80
{
    int nAlways;                            // 0x00
    int nNever;                             // 0x04
    int nByMonStats;                        // 0x08
};

extern SlotRule_14038CB80 g_0000000141646380[];   // 0x0000000141646380
extern int g_dwBitMasks[];                 // 0x0000000141578EC0

// 0x0000000140388F30
int sub_0000000140388F30(D2UnitStrc* pUnit, int nIndex)
{
    if (!pUnit || nIndex >= 16)
        return 0;

    SlotRule_14038CB80* pEntry = &g_0000000141646380[nIndex];
    if (pEntry->nAlways)
        return 1;

    if (pEntry->nNever || !pEntry->nByMonStats)
        return 0;

    Linked_140067150* pStats = sub_0000000140067150(pUnit->tableIndex, pUnit->dwClassId);
    if (!pStats)
        return 0;

    return pStats->aFlagBits[nIndex >> 3] & g_dwBitMasks[nIndex & 7];
}
