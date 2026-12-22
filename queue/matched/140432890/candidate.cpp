struct Unit;
struct QuestData {
    unsigned char reserved[24];
    void* context;
    bool eligible;
};
int UNITS_GetDistanceToOtherUnit(Unit*, void*); // 0x1402CADB0

// 0x140432890
void sub_0000000140432890(void*, Unit* player, QuestData* data)
{
    if (data->context && UNITS_GetDistanceToOtherUnit(player, data->context) < 5)
        data->eligible = true;
}
