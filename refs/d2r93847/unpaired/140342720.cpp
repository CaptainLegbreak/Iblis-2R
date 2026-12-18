// 0x0000000140342720  Source/D2Common/Path/Path.cpp
// PATH_SetUnitCollisionPattern, after D2MOO (source/D2Common/src/Path/Path.cpp, MIT) and Iblis-Codex.
// D2R reads the path through the accessor at 0x14034AE80 (unit +0x38) instead of pUnit->pDynamicPath.

struct D2UnitStrc;

struct D2DynamicPathStrc
{
    char _unk0x00[0x5C];
    int dwCollisionPattern;                          // +0x5C
};

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80

// 0x0000000140342720
void PATH_SetUnitCollisionPattern(D2UnitStrc* pUnit, int nCollisionPattern)
{
    sub_000000014034AE80(pUnit)->dwCollisionPattern = nCollisionPattern;
}
