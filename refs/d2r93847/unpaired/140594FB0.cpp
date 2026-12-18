// D2Game objects: applies the state (0x140436240), then refreshes the unit (0x140438970, tail call).

struct D2UnitStrc;
struct D2StatListStrc;

void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240
void sub_0000000140438970(D2UnitStrc* pUnit);   // 0x0000000140438970

// 0x0000000140594FB0
void sub_0000000140594FB0(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    sub_0000000140436240(nDataSet, pUnit, nState, pStatList);
    sub_0000000140438970(pUnit);
}
