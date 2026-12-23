struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc;
struct D2SkillsTxt
{
    char unk0x000[0x24];
    unsigned char nFlags;                   // 0x024
    char unk0x25[0x4F];
    short wAuraStat1;                       // 0x074
    char unk0x76[0x2A];
    short wAuraState;                       // 0x0A0
    short wAuraTargetState;                 // 0x0A2
    char unk0xA4[0x234];
    unsigned char nAiType;                  // 0x2D8
};
struct AiParams
{
    char unk0x00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0xC];
    int bInCombat;                          // 0x24
};
struct StatList;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250EA0

inline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pStatList, nStat << 16 | nLayer, pRecord);
}

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_0000000140489AC0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140489AC0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
struct Unit_140254A60;
struct Entry_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60

// Whether a hireling may use a skill now, by the skill's hireling type, its states and whether there is a target.
// 0x0000000140489BB0
int sub_0000000140489BB0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId, AiParams* pParams)
{
    const int bInCombat = pParams->bInCombat;
    D2UnitStrc* pTarget = pParams->pTarget;
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt || !sub_0000000140489AC0(pGame, pOwner, pUnit, nSkillId))
        return 0;
    if (bInCombat)
    {
        if (pSkillsTxt->nAiType != 4 && pSkillsTxt->nAiType != 13)
            return 0;
    }
    else if (pSkillsTxt->nAiType == 4 || pSkillsTxt->nAiType == 13)
    {
        return 0;
    }
    if (pSkillsTxt->nAiType == 1 && pSkillsTxt->wAuraState > 0 && sub_000000014029D380(pUnit, pSkillsTxt->wAuraState))
        return 0;
    if (!pTarget)
    {
        switch (pSkillsTxt->nAiType)
        {
        case 2:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
            return 0;
        }
    }
    if (pSkillsTxt->nAiType == 2)
    {
        if (pSkillsTxt->wAuraState > 0 && sub_000000014029D380(pUnit, pSkillsTxt->wAuraState))
            return 0;
        if (pSkillsTxt->wAuraTargetState > 0 && sub_000000014029D380(pTarget, pSkillsTxt->wAuraTargetState))
            return 0;
    }
    if (pSkillsTxt->nFlags & 4 && pSkillsTxt->wAuraState > 0 && sub_000000014029D380(pUnit, pSkillsTxt->wAuraState))
    {
        StatList* pStatList = reinterpret_cast<StatList*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), pSkillsTxt->wAuraState));
        if (pStatList && STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, pSkillsTxt->wAuraStat1, 0) >= 3)
            return 0;
    }
    return 1;
}
