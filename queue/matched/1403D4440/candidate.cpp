
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct Unit { int type; int nId; };
struct D2GameStrc { char unk0[0x106]; unsigned char nItemsTxtVersion; };
struct Record_1400670E0 { char aData[0x1FC]; };
struct Best_1403D4440 { Unit* pPlayer; char unk8[0x10]; int nCount; };
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
int sub_00000001403BACE0(Unit*,Unit*); // 0x00000001403BACE0
int sub_000000014031D080(D2GameStrc*,Unit*,Unit*); // 0x000000014031D080
static __forceinline int HasFlag_1403D4440(D2GameStrc* pGame,Unit* pTarget) { int nId=-1; if(pTarget) nId=LoadB(pTarget->nId); Record_1400670E0* pRecord=sub_00000001400670E0(pGame->nItemsTxtVersion,nId); if(!pRecord)return 0; return (unsigned char)pRecord->aData[0x3D]&2; }
// 0x00000001403D4440
Unit* sub_00000001403D4440(D2GameStrc* pGame,Unit* pTarget,Unit* pPlayer,Best_1403D4440* pBest)
{
 if(pPlayer && pPlayer->type==0) {
 unsigned int nCount=sub_00000001403BACE0(pTarget,pPlayer);
 if((int)nCount<=15) {
 if(HasFlag_1403D4440(pGame,pTarget)) {
  if(!sub_000000014031D080(pGame,pPlayer,pTarget) || (int)nCount>=pBest->nCount) return nullptr;
 }
 pBest->pPlayer=pPlayer; pBest->nCount=nCount; return pPlayer;
 }
 }
 return nullptr;
}



