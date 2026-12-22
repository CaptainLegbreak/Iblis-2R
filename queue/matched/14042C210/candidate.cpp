
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct Unit { int type; int nId; };
struct D2GameStrc { char unk0[0x106]; unsigned char nItemsTxtVersion; };
struct Record_14006CAE0 { char aData[0x1FC]; };
struct Best_14042C210 { Unit* pPlayer; char unk8[0x10]; int nCount; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
int sub_00000001404130C0(Unit*,Unit*); // 0x00000001404130C0
int sub_0000000140368470(D2GameStrc*,Unit*,Unit*); // 0x0000000140368470
static __forceinline int HasFlag_14042C210(D2GameStrc* pGame,Unit* pTarget) { int nId=-1; if(pTarget) nId=LoadB(pTarget->nId); Record_14006CAE0* pRecord=sub_000000014006CAE0(pGame->nItemsTxtVersion,nId); if(!pRecord)return 0; return (unsigned char)pRecord->aData[0x3D]&2; }
// 0x000000014042C210
Unit* sub_000000014042C210(D2GameStrc* pGame,Unit* pTarget,Unit* pPlayer,Best_14042C210* pBest)
{
 if(pPlayer && pPlayer->type==0) {
 unsigned int nCount=sub_00000001404130C0(pTarget,pPlayer);
 if((int)nCount<=15) {
 if(HasFlag_14042C210(pGame,pTarget)) {
  if(!sub_0000000140368470(pGame,pPlayer,pTarget) || (int)nCount>=pBest->nCount) return nullptr;
 }
 pBest->pPlayer=pPlayer; pBest->nCount=nCount; return pPlayer;
 }
 }
 return nullptr;
}



