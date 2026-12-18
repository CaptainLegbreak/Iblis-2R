// The unit's path value (0x140341D30) as a float, scaled by 1/256 and 1.5625. Written from the disassembly.

struct D2UnitStrc;
struct D2DynamicPathStrc;

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140341D30(D2DynamicPathStrc* pPath);   // 0x0000000140341D30

// 0x000000014079FC80
float sub_000000014079FC80(D2UnitStrc* pUnit)
{
    return static_cast<float>(sub_0000000140341D30(sub_000000014034AE80(pUnit))) * 0.00390625f * 1.5625f;
}
