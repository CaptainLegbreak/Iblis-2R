// 0x00000001404A6B90  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): plays the animation numbered nAnimId (never 0, line 773) on a unit. For a client-side
// request, the player's client gets packet 0x27 (unit type 1, the unit's id, kind 3, the animation id); otherwise
// the server looks the animation up by its decimal name for the game's +0x170 (0x1403CBA10), sets it on the unit
// (after 0x1403CBB00 on the unit's current one, if any) and schedules event 6 at its length.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2DynamicPathStrc;
struct D2AnimDataStrc;
struct D2AnimRecordStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int nAnimContext;                                // +0x170
};

#pragma pack(push, 1)
struct D2GSPacketSrv27Payload
{
    unsigned char nFlag0;                            // +0x00
    unsigned char nFlag1;                            // +0x01
    unsigned char nKind;                             // +0x02
    unsigned char nPad3;                             // +0x03
    unsigned short nAnimId;                          // +0x04
    unsigned short aValues[0xE];                     // +0x06
};

struct D2GSPacketSrv27
{
    unsigned char nHeader;                           // +0x00
    unsigned char nUnitType;                         // +0x01
    int nUnitId;                                     // +0x02
    D2GSPacketSrv27Payload tPayload;                 // +0x06

    D2GSPacketSrv27() : nHeader(0x27), tPayload() {}
};
#pragma pack(pop)

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_000000014047E340(D2ClientStrc* pClient, D2GSPacketSrv27* pPacket);   // 0x000000014047E340
int sub_0000000140083940(char* szDest, const char* szFormat, ...);   // 0x0000000140083940
D2AnimDataStrc* sub_0000000140349830(D2UnitStrc* pUnit);   // 0x0000000140349830
void sub_00000001403CBB00(D2AnimDataStrc* pAnimData);   // 0x00000001403CBB00
D2AnimDataStrc* sub_00000001403CBA10(const char* szName, int nContext);   // 0x00000001403CBA10
void sub_000000014034DDE0(D2UnitStrc* pUnit, D2AnimDataStrc* pAnimData);   // 0x000000014034DDE0
void sub_000000014034DD70(D2UnitStrc* pUnit, int nValue);   // 0x000000014034DD70
// The image folds identical getters: the animation's length is read by PATH_GetPrecisionY's body.
int PATH_GetPrecisionY(const D2DynamicPathStrc* pPath); // 0x00000001403419F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x00000001404A6B90
void sub_00000001404A6B90(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPlayer, unsigned short nAnimId, int bClient)
{
    if (nAnimId)
    {
        if (bClient)
        {
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
            D2GSPacketSrv27 tPacket;
#line 785 "D2Game\\src\\Ai\\AiTactics.cpp"
            tPacket.nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
            tPacket.nUnitType = 1;
            tPacket.tPayload.nKind = 3;
            tPacket.tPayload.nAnimId = nAnimId;
            tPacket.tPayload.nFlag0 = 1;
            sub_000000014047E340(pClient, &tPacket);
        }
        else
        {
            char szName[16];
            sub_0000000140083940(szName, "%d", nAnimId);
            if (D2AnimDataStrc* pCurrent = sub_0000000140349830(pUnit))
            {
                sub_00000001403CBB00(pCurrent);
            }

            D2AnimDataStrc* pAnimData = sub_00000001403CBA10(szName, pGame->nAnimContext);
            if (pAnimData)
            {
                sub_000000014034DDE0(pUnit, pAnimData);
                sub_000000014034DD70(pUnit, 1);
                EVENT_SetEvent(pGame, pUnit, 6, PATH_GetPrecisionY(reinterpret_cast<const D2DynamicPathStrc*>(pAnimData)), 0, 0, 0);
            }
        }
    }
    else
    {
#line 773 "D2Game\\src\\Ai\\AiTactics.cpp"
        D2_ASSERT(nAnimId);
    }
}
