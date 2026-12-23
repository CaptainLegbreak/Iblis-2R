struct D2UnitStrc;
struct QuestData {
    unsigned char reserved[24];
    void* context;
    bool eligible;
};
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0

// 0x140432890
void sub_0000000140432890(void*, D2UnitStrc* player, QuestData* data)
{
    if (data->context && UNITS_GetDistanceToOtherUnit(player, (D2UnitStrc*)data->context) < 5)
        data->eligible = true;
}
