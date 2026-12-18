// 0x0000000140418F40  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): a unit iteration callback that accepts live monsters (unit type 1, not dead per 0x14034C2C0).
struct D2GameStrc;
struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0

// 0x0000000140418F40
int sub_0000000140418F40(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    if (UNITS_GetUnitType(pUnit) == 1 && !sub_000000014034C2C0(pUnit))
    {
        return 1;
    }

    return 0;
}
