struct D2GameStrc;
struct D2UnitStrc;
struct D2AiNearbyTarget
{
    D2UnitStrc* pBestUnit;
    unsigned char pad08[16];
    int nBestDistance;
    unsigned char pad1C[12];
    D2UnitStrc* pIgnore;
};
int AIUTIL_CheckLivingTarget(D2GameStrc*, D2UnitStrc*, D2UnitStrc*); // 0x0000000140597840
int sub_0000000140596720(D2UnitStrc*, D2UnitStrc*); // 0x0000000140596720
int AIUTIL_GetThreatScore(D2UnitStrc*); // 0x0000000140596C20
int sub_0000000140597490(D2UnitStrc*, D2UnitStrc*); // 0x0000000140597490
// 0x00000001405978B0
int AIUTIL_ConsiderNearbyThreat(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiNearbyTarget* pSearch)
{
    if (pTarget == pSearch->pIgnore || !AIUTIL_CheckLivingTarget(pGame, pUnit, pTarget))
        return 0;
    const int nDistance = sub_0000000140596720(pTarget, pUnit);
    if (nDistance > 48 || AIUTIL_GetThreatScore(pTarget) <= 1 || nDistance >= pSearch->nBestDistance
        || !sub_0000000140597490(pUnit, pTarget))
        return 0;
    pSearch->pBestUnit = pTarget;
    pSearch->nBestDistance = nDistance;
    return 0;
}
