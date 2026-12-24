#include "D2Assert.h"
#pragma pack(push, 1)
struct Packet_1400FD660
{
    unsigned char nHeader;      // 0x00
    unsigned char unk0x01;      // 0x01
    int nUnitId;                // 0x02
    unsigned char bLeft;        // 0x06
    unsigned short nSkill;      // 0x07
    int nValue;                 // 0x09
};
#pragma pack(pop)
struct PlayerData_1400FD660 { char unk0x00[0x210]; unsigned int nRightTick; unsigned int nLeftTick; };
struct Unit { int type; char gap4[0xC]; PlayerData_1400FD660* pPlayerData; };
struct SkillSlot_1400FD660 { char unk0x00[0x20]; unsigned char bBound; char unk0x21[0x57]; };
struct ClientState_1400FD660 { char unk0x00[0x1610]; SkillSlot_1400FD660* pSkills; };
extern unsigned int g_0000000141EC1638;   // 0x0000000141EC1638
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
ClientState_1400FD660* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
int sub_00000001401501D0(bool bFlag, int nId, int nInstance);   // 0x00000001401501D0
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId);   // 0x00000001401488E0
struct Unit_140290290;
struct Unit_140290350;
void sub_0000000140290290(Unit_140290290* pUnit, int nId, int nValue);   // 0x0000000140290290
void sub_0000000140290350(Unit_140290350* pUnit, int nId, int nValue);   // 0x0000000140290350

// Applies a server "set skill" message to a player: ignores it when older than the last one seen; for the local
// player, a skill with no key binding is cleared and the hand is reported unset; then sets the left or right skill.
// 0x00000001400FD660
void sub_00000001400FD660(Packet_1400FD660* pPacket)
{
    unsigned short nSkill = pPacket->nSkill;
    int nValue = pPacket->nValue;
    Unit* pPlayer = sub_000000014006DD30(pPacket->nUnitId, 0);
    if (!pPlayer)
        return;
    D2_ASSERT(pPlayer->type == 0);
    PlayerData_1400FD660* pData = pPlayer->pPlayerData;
    const auto local_136 = pPacket->bLeft;
if (pData && (local_136 ? pData->nRightTick : pData->nLeftTick) > g_0000000141EC1638)
        return;
    if (g_0000000141EBE4B7 && pPlayer == sub_0000000140073B10(g_PlayerIndex))
    {
        ClientState_1400FD660* pState = sub_00000001400D4F90();
        int nId = nSkill;
        if ((unsigned int)(nId - 0x165) > 7 && nId != 0x172 && pState->pSkills[nId].bBound && sub_00000001401501D0(false, nId, -1) == -1)
        {
            nSkill = 0;
            
            sub_00000001401488E0(0x3C, pPacket->bLeft ? 0x80000000 : 0, nValue);
nValue = -1;
        }
    }
    if (pPacket->bLeft)
        sub_0000000140290290((Unit_140290290*)pPlayer, nSkill, nValue);
    else
        sub_0000000140290350((Unit_140290350*)pPlayer, nSkill, nValue);
}
