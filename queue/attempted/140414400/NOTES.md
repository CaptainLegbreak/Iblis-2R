
## 2r-lanes0709-esk (esk), 2026-12-16 18:34:32

Gameplay nearest-target callback reconstructed. Exclude target atsearch+0x28, Check3FB0(game,source,target) (callee independently read:3 input registers, fourth is scratch), distance(source/target) <=48, player or eligible monster byte89>1, closer thansearch+0x18 andline-check4134B0, then updatebest at0anddistance18. Always returnsint0. Baseline has156 B but savesRSI onlyafterCheckcall; original savesall four registers upfront, firstcall at+0x23 vsours+0x1E. Nestedboolean form158 B; combinedpredicate andC++17 preserve156 B relocation-offset mismatch. Matcher distance isNone for this, so tools will not donate best.cpp. Full source reconstruction preserved below for future agent, not claimed as an exact match.

```cpp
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
    if (pTarget == pSearch->pExcluded || !sub_0000000140413FB0(pGame, pSource, pTarget)) return 0;
    int nDistance = sub_00000001404130C0(pTarget, pSource);
    if (nDistance > 48 || !pTarget) return 0;
    if (pTarget->nType != 0)
    {
        if (pTarget->nType != 1) return 0;
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pTarget->nVersion, pTarget->nClassId);
        if (!pRecord || pRecord->nCount <= 1) return 0;
    }
    if (nDistance < pSearch->nDistance && sub_00000001404134B0(pSource, pTarget))
    {
        pSearch->pBest = pTarget;
        pSearch->nDistance = nDistance;
    }
    return 0;
}

```
