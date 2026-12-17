struct Game_1403DB810;
struct MonsterData_1403DB810 {char p0[0x1a];unsigned char typeFlags;char p1b[5];unsigned char mods[9];};
struct Unit_1403DB810 {int type;char p4[0xc];MonsterData_1403DB810* monster;};
typedef void(*ModFn_1403DB810)(Game_1403DB810*,Unit_1403DB810*,int,int);
struct Callbacks_1403DB810 {ModFn_1403DB810 callbacks[6];};
extern const Callbacks_1403DB810 g_0000000141732D20[]; // 0x0000000141732D20
inline int Unique_1403DB810(Unit_1403DB810* u){if(u&&u->type==1&&u->monster)return(u->monster->typeFlags>>3)&1;return 0;}
inline unsigned char* Mods_1403DB810(Unit_1403DB810* u){if(u&&u->type==1){auto m=u->monster;return m?m->mods:nullptr;}return nullptr;}
// D2MOO MonsterUnique.cpp MONSTERUNIQUE_ExecuteUModCallbacks, with retail callback2 single-id dispatch.
// 0x00000001403DB810
void sub_00000001403DB810(Game_1403DB810* game,Unit_1403DB810* unit,Unit_1403DB810* missile,int callback,int selected){
 int unique=Unique_1403DB810(unit);auto mods=Mods_1403DB810(unit);if(!mods||!*mods)return;
 if(callback==2){if(selected<=0||selected>44)return;auto m=Mods_1403DB810(unit);if(!m)return;long long i=0;for(;i<9;++i)if((unsigned char)selected&&m[i]==(unsigned char)selected)break;if(i==9)return;auto fn=g_0000000141732D20[(unsigned char)selected].callbacks[2];if(fn)fn(game,unit,(unsigned char)selected,unique);}
 else if(callback==5){for(long long i=0;i<9;++i){auto fn=g_0000000141732D20[mods[i]].callbacks[5];if(fn)fn(game,missile,mods[i],unique);}}
 else {for(long long i=0;i<9;++i){auto fn=g_0000000141732D20[mods[i]].callbacks[callback];if(fn)fn(game,unit,mods[i],unique);}}
}
