#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    unsigned int id;                        // 0x008
    char pad00C[0x58];
    int nFrameCount;                        // 0x064
};
struct UnitHashTable_140067470
{
    Unit* apFirst[128];                    // 0x000
};
struct Unit_140067700;
Unit_140067700* sub_0000000140067470(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct D2UnitStrc;
int UNITS_GetMeleeRange(D2UnitStrc* pUnit);   // 0x000000014023BB60
int sub_000000014023CB60(D2UnitStrc* pUnit);   // 0x000000014023CB60
struct Search_140193010
{
    void* pFound;       // 0x00
    int nIndex;         // 0x08
    void* pFallback;    // 0x10
    int nKeyA;          // 0x18
    int nKeyB;          // 0x1C
    int nCount;         // 0x20
};
int sub_00000001401819F0(void* pItem, Search_140193010* pSearch);   // 0x00000001401819F0
// iblis: differs the walker hands the visitor this search record as its context, typed here for the call site
void sub_0000000140181660(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_140193010*), Search_140193010* pSearch, int nFlags);   // 0x0000000140181660
struct Unit_140237D10;
struct Link_140237D10;
void sub_0000000140237D10(Unit_140237D10* pUnit, Link_140237D10* pTarget);   // 0x0000000140237D10
struct Unit_14006C370;
void sub_000000014006C370(Unit_14006C370* pUnit, int bInitialize);   // 0x000000014006C370
struct HitClassSound
{
    int nSound;                             // 0x00
    int nUnk04;                             // 0x04
};
extern HitClassSound g_00000001418F8250[];   // 0x00000001418F8250
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

struct SkillRecord
{
    short id;                               // 0x00
};
struct D2SkillStrc
{
    SkillRecord* pSkillsTxt;                // 0x00
    char pad08[0x24];
    int nTargetType;                        // 0x2C
    int nTargetGUID;                          // 0x30
};
struct SkillEvent_14018FB20
{
    Unit* pUnit;                            // 0x00
    int nSkill;                             // 0x08
    int nState;                             // 0x0C
    int n10;                                // 0x10
    bool b14;                               // 0x14
    SkillEvent_14018FB20() { n10 = -1; b14 = false; }
};

inline Unit* FindUnit(int nUnitId, int nUnitType) { return reinterpret_cast<Unit*>(sub_0000000140067470(reinterpret_cast<Unit_140067700**>(g_0000000141DCF310[nUnitType].apFirst), nUnitId & 0x7F, nUnitId, nUnitType)); }
inline Unit* FindNearest(Unit* pUnit, int nX, int nY, int nRange, int nFlags, int nKey, int* pCount)
{
    Search_140193010 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = nKey;
    tSearch.nKeyB = nKey;
    tSearch.nCount = 0;
    if (nFlags == 0)
        nFlags = 0x583;
    nFlags |= 0xA280;
    sub_0000000140181660(pUnit, nX, nY, nRange, nFlags, sub_00000001401819F0, &tSearch, 0);
    if (!tSearch.pFound)
        tSearch.pFound = tSearch.pFallback;
    if (pCount)
        *pCount = tSearch.nCount;
    return static_cast<Unit*>(tSearch.pFound);
}
inline int GetHitClassSound(int nHitClass)
{
    const int nBase = nHitClass & 15;
    D2_ASSERT(nBase >= 0 && nBase < 14);
    return g_00000001418F8250[nBase].nSound;
}
inline void SetFrameCount(Unit* pUnit, int nFrames)
{
    D2_ASSERT(pUnit);
    pUnit->nFrameCount = nFrames << 8;
}
inline void SendStarted(Unit* pUnit, D2SkillStrc* pSkill)
{
    SkillEvent_14018FB20 tEvent;
    tEvent.pUnit = pUnit;
    tEvent.nSkill = pSkill->pSkillsTxt->id;
    tEvent.nState = 2;
    Notify(reinterpret_cast<char*>(Events()) + 0x288, &tEvent);
}
inline void SendFailed(Unit* pUnit, D2SkillStrc* pSkill)
{
    SkillEvent_14018FB20 tEvent;
    tEvent.pUnit = pUnit;
    tEvent.nSkill = pSkill->pSkillsTxt->id;
    tEvent.nState = 3;
    Notify(reinterpret_cast<char*>(Events()) + 0x288, &tEvent);
}

inline void SetInt(int* p, int n) { *p = n; }
inline void Fill(SkillEvent_14018FB20& tEvent, Unit* pUnit, D2SkillStrc* pSkill) { tEvent.pUnit = pUnit; tEvent.nSkill = pSkill->pSkillsTxt->id; tEvent.nState = 2; Notify(reinterpret_cast<char*>(Events()) + 0x288, &tEvent); }
// Starts a skill's attack at its target, or at the nearest one in reach; without any the unit only waits.
// __restrict, allowed with proof (owner, 2026-12-30). pStarted never overlaps the unit, the skill or the target: the function
// has two calls, 0x14018FE1B and 0x14018FE77, both in 0x14018FCE0, and its address is taken nowhere. Both calls pass the address
// of an int of the caller's own stack frame (rsp+0x90) that no other object is given, while units and skills are game objects.
// 0x000000014018FB20
void sub_000000014018FB20(Unit* pUnit, D2SkillStrc* pSkill, int nUnused, int* __restrict pStarted)
{
    const int nTargetType = pSkill->nTargetType;
    const int nTargetGUID = pSkill->nTargetGUID;
    Unit* pTarget = nullptr;
    if (nTargetType != 6)
        pTarget = FindUnit(nTargetGUID, nTargetType);
    if (!pTarget)
        pTarget = FindNearest(pUnit, 0, 0, UNITS_GetMeleeRange(reinterpret_cast<D2UnitStrc*>(pUnit)) + 4, 0x100583, -1, nullptr);
    if (pTarget)
    {
        sub_0000000140237D10(reinterpret_cast<Unit_140237D10*>(pUnit), reinterpret_cast<Link_140237D10*>(pTarget));
        sub_000000014006C370(reinterpret_cast<Unit_14006C370*>(pUnit), 0);
        SOUNDINST_PlaySound(GetHitClassSound(sub_000000014023CB60(reinterpret_cast<D2UnitStrc*>(pUnit))), pUnit, nullptr, nullptr, false);
        *pStarted = 1;
        SendStarted(pUnit, pSkill);
        return;
    }
    SetFrameCount(pUnit, 4);
    SendFailed(pUnit, pSkill);
}
