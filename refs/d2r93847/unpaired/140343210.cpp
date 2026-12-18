// Path-gated update: when the unit has a dynamic path, passes the unit on to 0x140342240 with 1. Written from the
// disassembly.

struct D2UnitStrc;
struct D2DynamicPathStrc;

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140342240(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140342240

// 0x0000000140343210
void sub_0000000140343210(D2UnitStrc* pUnit)
{
    if (sub_000000014034AE80(pUnit))
    {
        sub_0000000140342240(pUnit, 1);
    }
}
