struct Unit { int nType; int nClassId; char unknown[0x1BD-8]; unsigned char nVersion; };
struct Record_1400670E0 { char unknown[0x89]; unsigned char nCount; char tail[0x1FC-0x8A]; };
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId); // 0x00000001400670E0
struct D2TargetSearch { Unit* pBest; char unknown[0x18-8]; int nDistance; char gap[0x28-0x1C]; Unit* pExcluded; };
int sub_00000001403BBB80(void* pGame, Unit* pSource, Unit* pTarget); // 0x00000001403BBB80
int sub_00000001403BACE0(Unit*, Unit*); // 0x00000001403BACE0
int sub_00000001403BB0D0(Unit* pSource, Unit* pTarget); // 0x00000001403BB0D0
// 0x00000001403BBF80
int sub_00000001403BBF80(void* pGame, Unit* pSource, Unit* pTarget, D2TargetSearch* pSearch)
{
    if (pTarget != pSearch->pExcluded && sub_00000001403BBB80(pGame, pSource, pTarget))
    {
        int nDistance = sub_00000001403BACE0(pTarget, pSource);
        if (nDistance <= 48 && pTarget)
        {
            bool bAllowed = pTarget->nType == 0;
            if (pTarget->nType == 1)
            {
                Record_1400670E0* pRecord = sub_00000001400670E0(pTarget->nVersion, pTarget->nClassId);
                bAllowed = pRecord && pRecord->nCount > 1;
            }
            if (bAllowed && nDistance < pSearch->nDistance && sub_00000001403BB0D0(pSource, pTarget))
            {
                pSearch->pBest = pTarget;
                pSearch->nDistance = nDistance;
            }
        }
    }
    return 0;
}
