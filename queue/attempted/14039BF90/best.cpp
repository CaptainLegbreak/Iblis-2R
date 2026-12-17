#include <intrin.h>
struct Game;struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Unit{int type;char pad[0x84];StatList* stats;char pad2[0x12d];unsigned char version;};
struct Damage{unsigned short flags;char pad[2];unsigned short hit;char pad2[0x12];int a;char pad3[4];int b;char pad4[8];int c,d,e,f;char pad5[0xe4];int extra;};
// Inferred external game-damage signatures from the observed calls; bodies are not substituted.
void sub_00000001403955A0(Game*,Unit*,Unit*,Damage*,int,unsigned char); // 0x1403955A0
void sub_00000001403972F0(Game*,Unit*,Unit*,Damage*); // 0x1403972F0
void sub_0000000140398FD0(Game*,Unit*,Unit*,Damage*); // 0x140398FD0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
// Actual generic stat lookup shape, inlined as in verified3C3140 and the STATLIST callers.
inline int GetLife(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(unit->version,6);if(!record)return 0;return sub_0000000140250F10(stats,0x60000,reinterpret_cast<StatRecord*>(record));}
// 0x14039BF90
void sub_000000014039BF90(Game* game,Unit* attacker,Unit* target,Damage* damage,unsigned char flag){if(!attacker)return;if(!target)return;int type=attacker->type;if(!(damage->hit&0x8380)&&(damage->hit&1)){int life=0;if(!(damage->flags&2))sub_00000001403955A0(game,attacker,target,damage,0,flag);sub_00000001403972F0(game,attacker,target,damage);int total=damage->f+damage->e+damage->d+damage->c+damage->b+damage->a;if(type==1)total+=damage->extra;life=GetLife(target);life&=~255;
// non-original: compiler boundary keeps the observed whole-life mask before the whole-damage mask.
_ReadWriteBarrier();total&=~255;if(total>life)damage->hit|=2;}sub_0000000140398FD0(game,attacker,target,damage);}
