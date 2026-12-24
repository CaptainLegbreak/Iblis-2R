struct Game_1403DF1D0;
struct MonsterData_1403DF1D0 {char p0[0x1a];unsigned char typeFlags;char p1b[5];unsigned char mods[9];};
struct Unit_1403DF1D0 {int type;char p4[0xc];MonsterData_1403DF1D0* monster;};
typedef void(*ModFn_1403DF1D0)(Game_1403DF1D0*,Unit_1403DF1D0*,int,int);
struct Callbacks_1403DF1D0 {ModFn_1403DF1D0 callbacks[6];};
extern const Callbacks_1403DF1D0 g_0000000141646A10[]; // 0x0000000141646A10
inline int Unique_1403DF1D0(Unit_1403DF1D0* u){if(u&&u->type==1&&u->monster)return(u->monster->typeFlags>>3)&1;return 0;}
inline unsigned char* Mods_1403DF1D0(Unit_1403DF1D0* u){if(u&&u->type==1){auto m=u->monster;return m?m->mods:nullptr;}return nullptr;}
// D2MOO MonsterUnique.cpp MONSTERUNIQUE_ExecuteUModCallbacks, with retail callback2 single-id dispatch.
// 0x00000001403DF1D0
void sub_00000001403DF1D0(Game_1403DF1D0* game,Unit_1403DF1D0* unit,Unit_1403DF1D0* missile,int callback,int selected){
 int unique=Unique_1403DF1D0(unit);auto mods=Mods_1403DF1D0(unit);if(!mods||!*mods)return;
 if(callback==2){if(selected<=0||selected>44)return;auto m=Mods_1403DF1D0(unit);if(!m)return;long long i=0;for(;i<9;++i)if((unsigned char)selected&&m[i]==(unsigned char)selected)break;if(i==9)return;auto fn=g_0000000141646A10[(unsigned char)selected].callbacks[2];if(fn)fn(game,unit,(unsigned char)selected,unique);}
 else if(callback==5){for(long long i=0;i<9;++i){auto fn=g_0000000141646A10[mods[i]].callbacks[5];if(fn)fn(game,missile,mods[i],unique);}}
 else {for(long long i=0;i<9;++i){auto fn=g_0000000141646A10[mods[i]].callbacks[callback];if(fn)fn(game,unit,mods[i],unique);}}
}
