// 0x0000000140117B10  skill selection
// D2R-only: selects a skill for the local player's left or right hand: when 0x1401187A0 accepts the skill and owner,
// sends packet 0x3C (the left flag in bit 31 of the skill id), sets the active skill (0x14033EC70 left,
// SKILLS_SetRightActiveSkill right) and stamps the time (0x14008F220) into the player data (+0x210 left, +0x214
// right). Returns whether it was accepted.

struct D2UnitStrc;

struct D2PlayerDataStrc
{
    char _unk0x000[0x210];
    int nLeftSkillTime;                              // +0x210
    int nRightSkillTime;                             // +0x214
};

int sub_00000001401187A0(int nSkillId, int nOwnerGUID);   // 0x00000001401187A0
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
void sub_00000001400EC730(unsigned char nHeader, int nValue, int nOwnerGUID);   // 0x00000001400EC730
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void sub_000000014033EC70(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033EC70
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033EF10
int sub_000000014008F220();   // 0x000000014008F220

// 0x0000000140117B10
bool sub_0000000140117B10(int nSkillId, unsigned char bLeft, int nOwnerGUID)
{
    const bool bAccepted = sub_00000001401187A0(nSkillId, nOwnerGUID) != 0;
    if (bAccepted)
    {
        D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
        sub_00000001400EC730(0x3C, (bLeft << 31) | nSkillId, nOwnerGUID);
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
        if (bLeft)
        {
            sub_000000014033EC70(pPlayer, nSkillId, nOwnerGUID);
            if (pPlayerData)
            {
                pPlayerData->nLeftSkillTime = sub_000000014008F220();
            }
        }
        else
        {
            SKILLS_SetRightActiveSkill(pPlayer, nSkillId, nOwnerGUID);
            if (pPlayerData)
            {
                pPlayerData->nRightSkillTime = sub_000000014008F220();
            }
        }
    }

    return bAccepted;
}
