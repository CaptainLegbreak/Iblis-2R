// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct UNIT;
struct ItemData
{
    char _unk0x00[0x30];
    int n38;                                // 0x30
};

ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50

// 0x0000000140C16700
void sub_0000000140C16700(UNIT* pArg1, int nArg2)
{
    UnitGetItemData(pArg1)->n38 = nArg2;
}
