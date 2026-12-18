// D2Game item modes: whether 0x14046D8F0 finds a unit for the class.

struct D2UnitStrc;

D2UnitStrc* sub_000000014046D8F0(D2UnitStrc* pUnit, int nClassId);   // 0x000000014046D8F0

// 0x000000014046DC50
bool sub_000000014046DC50(D2UnitStrc* pUnit, int nClassId)
{
    return sub_000000014046D8F0(pUnit, nClassId) != nullptr;
}
