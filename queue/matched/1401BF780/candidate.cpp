#include "D2Assert.h"
struct Unit{char gap[0x1BD];unsigned char version;};
struct Record_1401B7560{char gap[0x164];short sound;char gap166[6];int calc[3];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs actual Skills row sound164/clientCalc16C projection.
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct Level{char gap[0x1F8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct Room{char gap[0x18];DrlgRoom*drlg;};
Room*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs actual Unit/Room pointer identities; full ordinary Room->Drlg->Level type chain.
struct Unit_1400EE480;
struct Item_14011C0A0;
Item_14011C0A0* sub_000000014011C0A0(Unit_1400EE480* pOwner, int nIndex);   // 0x000000014011C0A0
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
void sub_00000001401BF450(Unit*,Record_1401B7560*,int,int); // 0x1401BF450
// Known complete primary CreateSprayMissile helper role, actual four inputs Unit/record/id/level order preserved; body opaque.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Town(Room*r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;default:return 0;}}
// Complete primary Unknown004F1430.cpp283, ordinary local sound and visual missile APIs unchanged.
// 0x1401BF780
int sub_00000001401BF780(Unit*u,int id,int level){auto v=Version(u);auto row=sub_0000000140067390(v,id);if(!row)return 0;auto room=UNITS_GetRoom(u);int town=!room||Town(room);if(row->sound>0){auto handle=((void*)sub_000000014011C0A0(reinterpret_cast<Unit_1400EE480*>(u), row->sound));if(town){if(handle)sub_00000001400EE480(handle, reinterpret_cast<Unit_1400EE480*>(u), 1);}else if(!handle)sub_00000001400F0180(row->sound,u,nullptr,nullptr,false);}if(town)return 0;int passes=sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),row->calc[0],id,level);for(int i=0;i<passes;++i){sub_00000001401BF450(u,row,id,level);sub_00000001401BF450(u,row,id,level);sub_00000001401BF450(u,row,id,level);}return 1;}
