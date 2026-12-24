// EVENTS_StaminaRegen, primary PlrModes.cpp1564. Source-identified PlayerEvent stat-regeneration
// callee; full current306B flow corroborates stats10/28, modes1/2/5/6, max-stamina and capped write10.
struct Game;struct StatList;struct Record_1400DD5D0;
struct Unit{char gap[0xC];int mode;char gap10[0x78];StatList*stats;char gap90[0x12D];unsigned char version;};
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,Record_1400DD5D0*); // 0x000000014020BB70
// iblis: differs canonical matched record type of actual0F94C0, same physical full-stat lookup.
static __declspec(noinline) int sub_000000014020FB10(Unit*);
void sub_000000014020E5D0(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs complete caller Unit view; actual ushort-layer field preserved.
// Actual full stat getter used by matched2562D0 with generic stat/layer0, inlined by retail LTCG.
__forceinline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(u->version,stat);if(!record)return 0;return sub_000000014020BB70(list,stat<<16,record);}
// Full actual matched2562D0 body, private/noinline for real LTCG call-boundary knowledge; independently compare below.
// 0x000000014020FB10
static int sub_000000014020FB10(Unit*unit){int value;if(!unit)value=0;else{StatList*stats=unit->stats;if(!stats)value=0;else{Record_1400DD5D0*record=sub_00000001400DD5D0(unit->version,11);if(!record)value=0;else value=sub_000000014020BB70(stats,11<<16,record);}}return value;}
// Two physical inputs source-correlated to modern regeneration dispatcher; Game first is unused here,
// unchanged. Modern walking-mode arm recovers even atzero stamina (classic early-zero guard is absent).
// 0x0000000140338760
void sub_0000000140338760(Game*,Unit*u){
 if(!u)return;
 int stamina=Stat(u,10);
 int shift=8;
 const int bonus=Stat(u,28);
 const int mode=u?u->mode:0;
 switch(mode){case 6:shift=9;break;case 2:shift=9;break;case 1:case 5:break;default:if(bonus<1000)return;break;}
 const int maximum=sub_000000014020FB10(u);
 if(stamina<maximum){int add=maximum>>shift;if(bonus)add+=(bonus*add)/100;stamina+=add;if(stamina>maximum)stamina=maximum;sub_000000014020E5D0(u,10,stamina,0);}
}
