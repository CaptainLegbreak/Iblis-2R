#include "D2Assert.h"
struct D2ClientStrc;
struct D2PlayerDataStrc { char unk0x00[0xF0]; D2ClientStrc* pClient; /*0xF0*/ };
struct D2UnitStrc { int type; /*0x00*/ char pad04[0x0C]; D2PlayerDataStrc* pPlayerData; /*0x10*/ };
struct Flags_1403F3FF0 { char pad00[0x2C]; unsigned char b2C; unsigned char b2D; };
struct Holder_1403F3FF0 { Flags_1403F3FF0* pFlags; };
struct Owner_1403F3FF0 { char pad00[0x104]; unsigned char nSlot; /*0x104*/ };
void sub_00000001402E9FE0(D2ClientStrc* pClient, int nValue, int nSlot);   // 0x00000001402E9FE0
struct D2BitBufferStrc;
struct D2GameStrc;

// 0x00000001403F3FF0
void sub_00000001403F3FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2BitBufferStrc* pQuestFlags)
{
    Owner_1403F3FF0* pOwner = (Owner_1403F3FF0*)pGame;
    Holder_1403F3FF0* pHolder = (Holder_1403F3FF0*)pQuestFlags;
    D2_ASSERT(pHolder);
    pHolder->pFlags->b2D |= 0x20;
    pHolder->pFlags->b2C |= 1;
    pHolder->pFlags->b2D |= 8;
    int nSlot = pOwner->nSlot;
    D2ClientStrc* pClient = (pUnit && pUnit->type == 0) ? pUnit->pPlayerData->pClient : nullptr;
    sub_00000001402E9FE0(pClient, 3, nSlot);
}
