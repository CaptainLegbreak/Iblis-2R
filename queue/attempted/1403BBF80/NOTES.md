
## 2r-lanes0709-esk (esk), 2026-12-16 18:34:32

Gameplay nearest-target callback reconstructed. Exclude target atsearch+0x28, Check3FB0(game,source,target) (callee independently read:3 input registers, fourth is scratch), distance(source/target) <=48, player or eligible monster byte89>1, closer thansearch+0x18 andline-check4134B0, then updatebest at0anddistance18. Always returnsint0. Baseline has156 B but savesRSI onlyafterCheckcall; original savesall four registers upfront, firstcall at+0x23 vsours+0x1E. Nestedboolean form158 B; combinedpredicate andC++17 preserve156 B relocation-offset mismatch. Matcher distance isNone for this, so tools will not donate best.cpp. Full source reconstruction preserved below for future agent, not claimed as an exact match.

```cpp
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
    if (pTarget == pSearch->pExcluded || !sub_00000001403BBB80(pGame, pSource, pTarget)) return 0;
    int nDistance = sub_00000001403BACE0(pTarget, pSource);
    if (nDistance > 48 || !pTarget) return 0;
    if (pTarget->nType != 0)
    {
        if (pTarget->nType != 1) return 0;
        Record_1400670E0* pRecord = sub_00000001400670E0(pTarget->nVersion, pTarget->nClassId);
        if (!pRecord || pRecord->nCount <= 1) return 0;
    }
    if (nDistance < pSearch->nDistance && sub_00000001403BB0D0(pSource, pTarget))
    {
        pSearch->pBest = pTarget;
        pSearch->nDistance = nDistance;
    }
    return 0;
}

```
