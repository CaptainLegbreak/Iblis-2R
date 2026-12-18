// AiThink3.cpp: sets *pDone when there is no monster or it is dead (its mode read first). Written from the
// disassembly.

struct D2UnitStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int MONSTERS_IsDead(D2UnitStrc* pUnit);   // 0x00000001403AF150

// 0x00000001405C2F10
void sub_00000001405C2F10(D2UnitStrc* pMonster, bool* pDone)
{
    if (!pMonster)
    {
        *pDone = true;
        return;
    }

    UNITS_GetUnitMode(pMonster);
    if (MONSTERS_IsDead(pMonster))
        *pDone = true;
}
