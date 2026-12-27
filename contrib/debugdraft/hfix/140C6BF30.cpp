// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x9C];
    unsigned char nA4;                      // 0x9C
};

int StatsGetState(UNIT*, int);   // 0x00000001409D1C80
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name
void* AdvancedStashGetItem(void*, int);   // 0x0000000140C6BA90
// iblis: differs this caller does not show the class behind the pointer
bool sub_0000000140C6BFE0(UNIT*);   // 0x0000000140C6BFE0
// iblis: differs this caller does not show the class behind the pointer

// 0x0000000140C6BF30
void* sub_0000000140C6BF30(UNIT* pArg1, int nArg2)
{
    if (!StatsGetState(pArg1, 209))
        return nullptr;
    UNIT* pLocal1 = (UNIT*)AdvancedStashGetItem(pArg1, nArg2);
    if (!pLocal1)
        return nullptr;
    if (!sub_0000000140C6BFE0(pLocal1))
        return nullptr;
    ItemData* pLocal2 = UnitGetItemData(pLocal1);
    if (!pLocal2->nA4)
        return nullptr;
    pLocal2->nA4 = (unsigned char)(pLocal2->nA4 - 1);
    return pLocal1;
}
