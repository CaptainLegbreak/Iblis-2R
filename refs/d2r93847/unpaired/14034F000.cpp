// Forwards its three arguments to 0x1403519E0 (tail call; that function asserts the unit at Units.cpp line 4376).

struct D2UnitStrc;

void sub_00000001403519E0(D2UnitStrc* pUnit, int nArg1, int nArg2);   // 0x00000001403519E0

// 0x000000014034F000
void sub_000000014034F000(D2UnitStrc* pUnit, int nArg1, int nArg2)
{
    sub_00000001403519E0(pUnit, nArg1, nArg2);
}
