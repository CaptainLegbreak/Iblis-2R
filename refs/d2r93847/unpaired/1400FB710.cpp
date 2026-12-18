// D2Client unit modes: passes the unit's dynamic path (0x14034AE80) to 0x140380AE0 (tail call).

struct D2UnitStrc;
struct D2DynamicPathStrc;

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140380AE0(D2DynamicPathStrc* pPath);   // 0x0000000140380AE0

// 0x00000001400FB710
void sub_00000001400FB710(D2UnitStrc* pUnit)
{
    sub_0000000140380AE0(sub_000000014034AE80(pUnit));
}
