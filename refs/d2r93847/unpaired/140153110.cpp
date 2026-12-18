// 0x0000000140153110  Source/D2Client/Engine/Gfx.cpp
// Based on Iblis-Codex GFX_RefreshUnitGfx (Source/D2Client/ENGINE/Gfx.cpp): converts the unit's type, class and mode
// (0x14033A1F0) and reloads the graphics of a player, monster or object in that mode. D2R reads the type and class
// through the accessors and passes the second argument to the monster loader.
struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit);   // 0x00000001403494F0
void sub_000000014033A1F0(D2UnitStrc* pUnit, int* pUnitType, int* pClassId, int* pMode, const char* szFile, int nLine);   // 0x000000014033A1F0
void* sub_0000000140155EE0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140155EE0
void sub_00000001401951D0(D2UnitStrc* pUnit, int nMode, bool bArg);   // 0x00000001401951D0
void sub_00000001401561F0(D2UnitStrc* pUnit, int nMode, int nArg, int nArg2);   // 0x00000001401561F0
void sub_0000000140155850(D2UnitStrc* pUnit, int nMode);   // 0x0000000140155850

// 0x0000000140153110
void GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int nArg)
{
    int nUnitType = UNITS_GetUnitType(pUnit);
#line 3610 "D2Client\\src\\Engine\\Gfx.cpp"
    int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    int nMode = UNITS_GetAnimOrSeqMode(pUnit);
#line 3612 "D2Client\\src\\Engine\\Gfx.cpp"
    sub_000000014033A1F0(pUnit, &nUnitType, &nClassId, &nMode, __FILE__, __LINE__);
    switch (nUnitType)
    {
    case 0:
    {
        const int nPlayerMode = nMode;
        if (sub_0000000140155EE0(pUnit, nPlayerMode))
        {
            sub_00000001401951D0(pUnit, nPlayerMode, true);
        }
        return;
    }

    case 1:
        sub_00000001401561F0(pUnit, nMode, nArg, 0);
        return;

    case 2:
        sub_0000000140155850(pUnit, nMode);
        return;

    default:
        return;
    }
}
