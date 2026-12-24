struct D2UnitStrc;
struct QuestData {
    unsigned char reserved[24];
    void* context;
    bool eligible;
};
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0

// 0x1403E6910
void sub_00000001403E6910(void*, D2UnitStrc* player, QuestData* data)
{
    if (data->context && UNITS_GetDistanceToOtherUnit(player, (D2UnitStrc*)data->context) < 5)
        data->eligible = true;
}
