#include "D2Assert.h"
// Complete primary ObjMode3078 BookShelf plus positively identified modern local item-code branch.
// Modern removed classic flag-clear/unused-coordinate block; all seven current assertions retained.
struct D2UnitStrc{int type,cls,id,mode;char gap10[0x108];unsigned dropCode;};
struct D2GameStrc{char gap[0x104];unsigned char difficulty,unused105,version;};
struct D2SeedStrc{unsigned low,high;};
struct ObjectRegion{D2SeedStrc seed;};
struct D2ObjOperateFnStrc{D2GameStrc*game;D2UnitStrc*object,*player;ObjectRegion*region;};
struct D2ItemDropStrc;
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
D2UnitStrc*sub_000000014032CE10(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x000000014032CE10
// Both ordinary APIs stay opaque; no callee source/parity/preservation claim.
extern const unsigned g_BookNightmareCodes[10]={0x77613120,0x77613220,0x77613320,0x77613420,0x77613520,0x77613620,0x77613720,0x77613820,0x77613920,0x77616120}; // 0x0000000141733720
extern const unsigned g_BookHellCodes[5]={0x77616220,0x77616320,0x77616420,0x77616520,0x77616620}; // 0x0000000141733748
// Labelled inferred ordinary item-code tables; exactly10/5 entries read after owned whole-flow proof.
extern "C" unsigned long _byteswap_ulong(unsigned long);
#pragma intrinsic(_byteswap_ulong)
__forceinline unsigned long long SEED_RollRandomNumber(D2SeedStrc*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=static_cast<unsigned>(n);s->high=static_cast<unsigned>(n>>32);return n;}
__forceinline void SetDropCode(D2UnitStrc*u,unsigned code){D2_ASSERT(u);u->dropCode=code;}
// 0x00000001403EB9C0
int OBJECTS_OperateFunction26_BookShelf(D2ObjOperateFnStrc*op,int nOperate){
 if(op->object&&op->object->mode!=0)return 0;
 sub_000000014027F320(op->object,2);
 if(op->game->version==3&&op->game->difficulty>0&&static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))%10==0){
  if(op->game->difficulty==1)SetDropCode(op->object,_byteswap_ulong(g_BookNightmareCodes[static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))%10]));
  else if(op->game->difficulty==2)SetDropCode(op->object,_byteswap_ulong(g_BookHellCodes[static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))%5]));
  else return 1;
 }else{
  int random=static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))%20;
  if(random>12){
   if(static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))&1)SetDropCode(op->object,0x206B6269);
   else SetDropCode(op->object,0x206B6274);
  }else{
   if(static_cast<unsigned>(SEED_RollRandomNumber(&op->region->seed))&1)SetDropCode(op->object,0x20637369);
   else SetDropCode(op->object,0x20637374);
  }
 }
 int itemLevel;
 sub_000000014032CE10(op->game,op->object,2,&itemLevel,nullptr,-1,0);
 D2_ASSERT(op->object&&op->object->mode!=0);
 return 1;
}
