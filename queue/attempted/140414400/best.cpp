struct Unit { int nType; int nClassId; char unknown[0x1BD-8]; unsigned char nVersion; };
struct Record_14006CAE0 { char unknown[0x89]; unsigned char nCount; char tail[0x1FC-0x8A]; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId); // 0x000000014006CAE0
struct D2TargetSearch { Unit* pBest; char unknown[0x18-8]; int nDistance; char gap[0x28-0x1C]; Unit* pExcluded; };
int sub_0000000140413FB0(void* pGame, Unit* pSource, Unit* pTarget); // 0x0000000140413FB0
int sub_00000001404130C0(Unit*, Unit*); // 0x00000001404130C0
int sub_00000001404134B0(Unit* pSource, Unit* pTarget); // 0x00000001404134B0
// 0x0000000140414400
int sub_0000000140414400(void* pGame, Unit* pSource, Unit* pTarget, D2TargetSearch* pSearch)
{
    if (pTarget != pSearch->pExcluded && sub_0000000140413FB0(pGame, pSource, pTarget))
    {
        int nDistance = sub_00000001404130C0(pTarget, pSource);
        if (nDistance <= 48 && pTarget)
        {
            bool bAllowed = pTarget->nType == 0;
            if (pTarget->nType == 1)
            {
                Record_14006CAE0* pRecord = sub_000000014006CAE0(pTarget->nVersion, pTarget->nClassId);
                bAllowed = pRecord && pRecord->nCount > 1;
            }
            if (bAllowed && nDistance < pSearch->nDistance && sub_00000001404134B0(pSource, pTarget))
            {
                pSearch->pBest = pTarget;
                pSearch->nDistance = nDistance;
            }
        }
    }
    return 0;
}
