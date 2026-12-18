struct D2GameStrc;
struct D2UnitStrc;
void* sub_0000000140595750(D2GameStrc*, D2UnitStrc*, void*, void*, void*, unsigned char); // 0x0000000140595750
// 0x00000001404A6720
void* AITACTICS_FindTargetWithinRange(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, int nRange, unsigned char nFlags)
{
    void* pTarget = sub_0000000140595750(pGame, pUnit, pTargetArgs, pDistance, pSearchArgs, nFlags);
    if (pTarget && *pDistance <= nRange)
        return pTarget;
    return nullptr;
}
