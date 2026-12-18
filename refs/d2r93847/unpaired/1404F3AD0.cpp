// 0x00000001404F3AD0  D2GAME_UpdateAttribute (Iblis-Codex PlrMsg.cpp, 1.14d 0x00548520): sends a stat update to
// the player, as its own stat or as another unit's. D2R passes a layer on for the player's own stats.
// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;

D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_00000001404782B0(D2ClientStrc* pClient, unsigned short nStatId, int nValue, unsigned short nLayer);   // 0x00000001404782B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_000000014047DFD0(D2ClientStrc* pClient, unsigned char nHeader, int nUnitGUID, unsigned short nStatId, int nValue, unsigned short nLayer);   // 0x000000014047DFD0

// 0x00000001404F3AD0
void D2GAME_UpdateAttribute(D2UnitStrc* pUnit, int nStatId, int nValue, D2UnitStrc* pOwner, unsigned short nLayer)
{
    D2ClientStrc* hClient = SUNIT_GetClientFromPlayer(pOwner);
#line 422 "D2Game\\src\\Player\\PlrMsg.cpp"
    D2_ASSERT(hClient);

    if (pUnit == pOwner)
    {
        sub_00000001404782B0(hClient, nStatId, nValue, nLayer);
    }
    else
    {
        sub_000000014047DFD0(hClient, 0x20, UNITS_GetUnitId(pUnit, "D2Game\\src\\Player\\PlrMsg.cpp", 430), nStatId, nValue, 0);
    }
}
