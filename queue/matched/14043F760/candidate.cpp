#include "D2Assert.h"
struct D2ClientStrc;
struct D2PlayerDataStrc { char unk0x00[0xF0]; D2ClientStrc* pClient; /*0xF0*/ };
struct D2UnitStrc { int type; /*0x00*/ char pad04[0x0C]; D2PlayerDataStrc* pPlayerData; /*0x10*/ };
struct Flags_14043F760 { char pad00[0x2C]; unsigned char b2C; unsigned char b2D; };
struct Holder_14043F760 { Flags_14043F760* pFlags; };
struct Owner_14043F760 { char pad00[0x104]; unsigned char nSlot; /*0x104*/ };
void sub_00000001403333B0(D2ClientStrc* pClient, int nValue, int nSlot);   // 0x00000001403333B0
// 0x000000014043F760
void sub_000000014043F760(Owner_14043F760* pOwner, D2UnitStrc* pUnit, Holder_14043F760* pHolder)
{
    D2_ASSERT(pHolder);
    pHolder->pFlags->b2D |= 0x20;
    pHolder->pFlags->b2C |= 1;
    pHolder->pFlags->b2D |= 8;
    int nSlot = pOwner->nSlot;
    D2ClientStrc* pClient = (pUnit && pUnit->type == 0) ? pUnit->pPlayerData->pClient : nullptr;
    sub_00000001403333B0(pClient, 3, nSlot);
}
