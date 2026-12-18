// Unit callback: counts the units that are present and not dead.

struct D2GameStrc;
struct D2UnitStrc;

int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0

// 0x0000000140507760
void sub_0000000140507760(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pCount)
{
    if (pUnit && !sub_000000014034C2C0(pUnit))
    {
        ++*pCount;
    }
}
