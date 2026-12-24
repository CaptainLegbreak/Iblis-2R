#include "D2Assert.h"
#pragma pack(push, 1)
struct Packet_1400E1420
{
    unsigned char nHeader;      // 0x00
    unsigned char unk0x01;      // 0x01
    int nUnitId;                // 0x02
    unsigned char bLeft;        // 0x06
    unsigned short nSkill;      // 0x07
    int nValue;                 // 0x09
};
#pragma pack(pop)
struct PlayerData_1400E1420 { char unk0x00[0x210]; unsigned int nRightTick; unsigned int nLeftTick; };
struct Unit { int type; char gap4[0xC]; PlayerData_1400E1420* pPlayerData; };
struct SkillSlot_1400E1420 { char unk0x00[0x20]; unsigned char bBound; char unk0x21[0x57]; };
struct ClientState_1400E1420 { char unk0x00[0x1610]; SkillSlot_1400E1420* pSkills; };
extern unsigned int g_0000000141DD2360;   // 0x0000000141DD2360
static char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
ClientState_1400E1420* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
int sub_0000000140125080(bool bFlag, int nId, int nInstance);   // 0x0000000140125080
void sub_0000000140120D50(unsigned char nMessage, int nArg, int nUnitId);   // 0x0000000140120D50
struct Unit_140249320;
struct Unit_1402493E0;
void sub_0000000140249320(Unit_140249320* pUnit, int nId, int nValue);   // 0x0000000140249320
void sub_00000001402493E0(Unit_1402493E0* pUnit, int nId, int nValue);   // 0x00000001402493E0

// Applies a server "set skill" message to a player: ignores it when older than the last one seen; for the local
// player, a skill with no key binding is cleared and the hand is reported unset; then sets the left or right skill.
// 0x00000001400E1420
void sub_00000001400E1420(Packet_1400E1420* pPacket)
{
    unsigned short nSkill = pPacket->nSkill;
    int nValue = pPacket->nValue;
    Unit* pPlayer = sub_0000000140067470(pPacket->nUnitId, 0);
    if (!pPlayer)
        return;
    D2_ASSERT(pPlayer->type == 0);
    PlayerData_1400E1420* pData = pPlayer->pPlayerData;
    const auto local_136 = pPacket->bLeft;
if (pData && (local_136 ? pData->nRightTick : pData->nLeftTick) > g_0000000141DD2360)
        return;
    if (g_0000000141DCF25F && pPlayer == sub_000000014006B290(g_PlayerIndex))
    {
        ClientState_1400E1420* pState = sub_00000001400BD800();
        int nId = nSkill;
        if ((unsigned int)(nId - 0x165) > 7 && nId != 0x172 && pState->pSkills[nId].bBound && sub_0000000140125080(false, nId, -1) == -1)
        {
            nSkill = 0;
            
            sub_0000000140120D50(0x3C, pPacket->bLeft ? 0x80000000 : 0, nValue);
nValue = -1;
        }
    }
    if (pPacket->bLeft)
        sub_0000000140249320((Unit_140249320*)pPlayer, nSkill, nValue);
    else
        sub_00000001402493E0((Unit_1402493E0*)pPlayer, nSkill, nValue);
}
