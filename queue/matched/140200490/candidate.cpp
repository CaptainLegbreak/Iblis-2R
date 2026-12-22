#include "D2Assert.h"
struct Unit{char gap[0x1BD];unsigned char version;};
struct Record_1401B7560{char gap[0x164];short sound;char gap166[6];int calc[3];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual Skills row sound164/clientCalc16C projection.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct Level{char gap[0x1F8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct Room{char gap[0x18];DrlgRoom*drlg;};
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs actual Unit/Room pointer identities; full ordinary Room->Drlg->Level type chain.
struct Unit_14010D840;
struct Item_1401414C0;
Item_1401414C0* sub_00000001401414C0(Unit_14010D840* pOwner, int nIndex);   // 0x00000001401414C0
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce);   // 0x000000014010D840
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
void sub_0000000140200160(Unit*,Record_1401B7560*,int,int); // 0x140200160
// Known complete primary CreateSprayMissile helper role, actual four inputs Unit/record/id/level order preserved; body opaque.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Town(Room*r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
// Complete primary Unknown004F1430.cpp283, ordinary local sound and visual missile APIs unchanged.
// 0x140200490
int sub_0000000140200490(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;auto room=UNITS_GetRoom(u);int town=!room||Town(room);if(row->sound>0){auto handle=((void*)sub_00000001401414C0(reinterpret_cast<Unit_14010D840*>(u), row->sound));if(town){if(handle)sub_000000014010D840(handle, reinterpret_cast<Unit_14010D840*>(u), 1);}else if(!handle)sub_000000014010F530(row->sound,u,nullptr,nullptr,false);}if(town)return 0;int passes=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level);for(int i=0;i<passes;++i){sub_0000000140200160(u,row,id,level);sub_0000000140200160(u,row,id,level);sub_0000000140200160(u,row,id,level);}return 1;}
