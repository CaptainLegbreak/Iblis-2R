// Source: Iblis-Codex MonsterMode.cpp1641; actual modern ModeChange has Unit8/direction20.
struct Game_1402EB5B0;
struct Unit_1402EB5B0;
struct Unit;
struct Timer { unsigned char type; char gap[0x38-1]; Timer* next; };
struct Unit { int type;char gap4[8];int mode;char gap10[0x148-0x10];Timer* timers; };
struct ModeChange { char gap[8];Unit* unit;char gap10[0x20-0x10];unsigned char direction; };
void sub_000000014032D230(Game_1402EB5B0*,Unit*,int); // 0x000000014032D230
// Ordinary CleanupDeath role/actual Game,Unit,direction ABI established by the complete identified caller.
void sub_0000000140387EA0(Game_1402EB5B0*,Unit*,unsigned char); // 0x0000000140387EA0
void sub_00000001402EB5B0(Game_1402EB5B0*,Unit_1402EB5B0*); // 0x00000001402EB5B0
// Actual Event.cpp280 Delete implementation inlined by LTCG; no timer accesses invented.
inline void Delete(Game_1402EB5B0* game,Unit* unit,int type) {
 Timer* timer=unit?unit->timers:nullptr;
 while(timer){Timer* next=timer->next;if(timer->type==type)sub_00000001402EB5B0(game,reinterpret_cast<Unit_1402EB5B0*>(timer));timer=next;}
}
// iblis: differs from opaque matched combat helper declaration only by the complete caller Unit view.
// 0x000000014038AEA0
int sub_000000014038AEA0(Game_1402EB5B0*game,ModeChange*change){
 Unit* unit=change->unit;
 if(!change->unit){sub_000000014032D230(game,unit,12);return 1;}
 if(unit->mode)sub_0000000140387EA0(game,unit,change->direction);
 sub_000000014032D230(game,unit,12);
 Delete(game,unit,8);Delete(game,unit,9);return 1;
}
