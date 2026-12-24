#include <intrin.h>
struct Game;struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Unit{int type;char pad[0x84];StatList* stats;char pad2[0x12d];unsigned char version;};
struct Damage{unsigned short flags;char pad[2];unsigned short hit;char pad2[0x12];int a;char pad3[4];int b;char pad4[8];int c,d,e,f;char pad5[0xe4];int extra;};
// Inferred external game-damage signatures from the observed calls; bodies are not substituted.
void sub_0000000140349FC0(Game*,Unit*,Unit*,Damage*,int,unsigned char); // 0x140349FC0
void sub_000000014034BCD0(Game*,Unit*,Unit*,Damage*); // 0x14034BCD0
void sub_000000014034DAB0(Game*,Unit*,Unit*,Damage*); // 0x14034DAB0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
// Actual generic stat lookup shape, inlined as in verified3C3140 and the STATLIST callers.
inline int GetLife(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(unit->version,6);if(!record)return 0;return GetTotal(stats,0x60000,reinterpret_cast<StatRecord*>(record));}
// 0x140350A70
void sub_0000000140350A70(Game* game,Unit* attacker,Unit* target,Damage* damage,unsigned char flag){if(!attacker)return;if(!target)return;int type=attacker->type;if(!(damage->hit&0x8380)&&(damage->hit&1)){long long life=0;if(!(damage->flags&2))sub_0000000140349FC0(game,attacker,target,damage,0,flag);sub_000000014034BCD0(game,attacker,target,damage);int total=damage->f+damage->e+damage->d+damage->c+damage->b+damage->a;if(type==1)total+=damage->extra;life=GetLife(target);life&=~255;
// non-original: compiler boundary keeps the observed whole-life mask before the whole-damage mask.
_ReadWriteBarrier();total&=~255;if(total>life)damage->hit|=2;}sub_000000014034DAB0(game,attacker,target,damage);}
