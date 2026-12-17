#include "D2Assert.h"
struct Context_14040D530 { char unk0[0x14]; unsigned char nClass; char unk15[0x4F]; unsigned short nMode; char unk66[4]; bool bEnabled; };
struct Flags_14040D530 { char unk0[0x18]; unsigned char nFlags18,nFlags19; };
// non-original: shared Refused/Accepted labels retain the predicate's common boolean exits.
// 0x000000014040D530
bool sub_000000014040D530(Context_14040D530* pContext,unsigned short nKey,void*,Flags_14040D530** ppFlags)
{
 D2_ASSERT(ppFlags);
 Flags_14040D530* pFlags=*ppFlags;
 unsigned char nFlags=pFlags->nFlags18;
 if (nFlags&1) goto Refused;
 if (nKey==0x14B) {
  if (nFlags&2) goto Refused;
  if (pContext->nMode!=0) {
   if(pContext->nMode!=2 || !pContext->bEnabled) goto Refused;
   if(pFlags->nFlags19&1) goto Refused;
  } else {
   if((signed char)nFlags<0) goto Refused;
  } } else {
  if(nKey==0xB1) { if(pContext->nClass!=1) goto Refused; }
  else if(nKey==0xC9) { if(pContext->nClass!=2) goto Refused; }
  else goto Refused;
  if(nFlags&2) goto Refused;
 }
Accepted:
 return true;
Refused:
 return false;
}




