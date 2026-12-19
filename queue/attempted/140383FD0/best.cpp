// EVENTS_StaminaRegen, primary PlrModes.cpp1564. Source-identified PlayerEvent stat-regeneration
// callee; full current306B flow corroborates stats10/28, modes1/2/5/6, max-stamina and capped write10.
struct Game;struct StatList;struct Record_1400F94C0;
struct Unit{char gap[0xC];int mode;char gap10[0x78];StatList*stats;char gap90[0x12D];unsigned char version;};
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,Record_1400F94C0*); // 0x0000000140250F10
// iblis: differs canonical matched record type of actual0F94C0, same physical full-stat lookup.
static __declspec(noinline) int sub_00000001402562D0(Unit*);
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs complete caller Unit view; actual ushort-layer field preserved.
// Actual full stat getter used by matched2562D0 with generic stat/layer0, inlined by retail LTCG.
__forceinline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400F94C0(u->version,stat);if(!record)return 0;return sub_0000000140250F10(list,stat<<16,record);}
// Full actual matched2562D0 body, private/noinline for real LTCG call-boundary knowledge; independently compare below.
// 0x00000001402562D0
static int sub_00000001402562D0(Unit*unit){int value;if(!unit)value=0;else{StatList*stats=unit->stats;if(!stats)value=0;else{Record_1400F94C0*record=sub_00000001400F94C0(unit->version,11);if(!record)value=0;else value=sub_0000000140250F10(stats,11<<16,record);}}return value;}
// Two physical inputs source-correlated to modern regeneration dispatcher; Game first is unused here,
// unchanged. Modern walking-mode arm recovers even atzero stamina (classic early-zero guard is absent).
// 0x0000000140383FD0
void sub_0000000140383FD0(Game*,Unit*u){
 if(!u)return;
 int stamina=Stat(u,10);
 int shift=8;
 const int bonus=Stat(u,28);
 const int mode=u?u->mode:0;
 switch(mode){case 6:shift=9;break;case 2:shift=9;break;case 1:case 5:break;default:if(bonus<1000)return;break;}
 const int maximum=sub_00000001402562D0(u);
 if(stamina<maximum){int add=maximum>>shift;if(bonus)add+=(bonus*add)/100;stamina+=add;if(stamina>maximum)stamina=maximum;sub_0000000140254410(u,10,stamina,0);}
}
