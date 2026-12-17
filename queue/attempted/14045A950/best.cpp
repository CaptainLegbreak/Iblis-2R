#include <intrin.h>
// Non-original compiler boundaries preserve separate flag predicates; volatile table-byte view preserves the observed full byte accessor.
// Non-original minimal unit/monster-table views follow the observed field accessors.
struct MonsterData{char p[0x1a];unsigned char flags;};struct Unit{unsigned type;int classId;int id,mode;MonsterData* monster;char p18[0x10c];unsigned flags,flagsEx;};struct Game{char p[0x106];unsigned char version;};struct Linked_14006CB50{char p[0xf0];unsigned char flags;};
Linked_14006CB50* sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
int sub_0000000140379B10(Game*,Unit*,Unit*,unsigned char); // 0x0000000140379B10
// 0x000000014045A950
int sub_000000014045A950(Game* game,Unit* owner,Unit* target){if(!target)return 0;if(target->type==1){auto record=sub_000000014006CB50(game->version,target->classId);if(!record||!(*(volatile unsigned char*)&record->flags&4))return 0;if(target->type==1&&target->monster&&(target->monster->flags&0x20))return 0;}auto flags=target->flags;if(!(flags&4))return 0;_ReadWriteBarrier();if(!(flags&8))return 0;_ReadWriteBarrier();if(!(flags&2))return 0;_ReadWriteBarrier();if(flags&0x10000)return 0;if(target->type==0){if(!target->mode||target->mode==17)return 0;}else if(target->type==1){if(!target->mode||target->mode==12)return 0;}else if(target->flagsEx&0x4000000)return 0;if(!sub_0000000140379B10(game,owner,target,1))return 0;return 1;}

