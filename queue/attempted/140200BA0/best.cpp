// Full Unknown004F1430.cpp381, validated ClientDo3.
struct Unit{int type;char gap4[0x120];unsigned flags;};
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Level{char gap[0x1F8];int id;};struct DrlgRoom{char gap[0x90];Level*level;};struct Room{char gap[0x18];DrlgRoom*drlg;};
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit/Room prefix identities.
int sub_0000000140076D10(Unit*,Unit*,int); // 0x140076D10
// Complete primary CUNIT_IsHostileTo ordinary role; actual modern third=-1 retained, API opaque.
// Full Dungeon.cpp1142 -> DrlgRoom level accessor -> town classifier layers.
inline int LevelId(DrlgRoom*r){return r->level->id;}
inline int IsTownLevel(int id){switch(id){case 1:case 40:case 75:case 103:case 109:return 1;}return 0;}
inline int Town(Room*r){if(!r)return 0;return IsTownLevel(LevelId(r->drlg));}
// 0x140200BA0
int sub_0000000140200BA0(Unit*u,int unusedId,int unusedLevel){int ok=0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target&&!Town(UNITS_GetRoom(u))&&!Town(UNITS_GetRoom(target))){switch(target->type){case 0:case 1:ok=sub_0000000140076D10(u,target,-1);break;}}if(!ok)return 0;if(u)u->flags|=0x40;return 1;}
