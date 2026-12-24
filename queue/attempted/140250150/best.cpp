#include "D2Assert.h"
#include <cstring>
// Non-original minimal unit animation/monster-data prefixes; offsets follow observed accesses.
struct MonsterData{char pad[0x2c];int lastFrame;};struct Unit{int type,id;char p8[4];int mode;MonsterData* monster;char p18[0x34];int alternateFrame;char p50[0xc];int frame;char p60[0xa];unsigned char transition;char p6b[0x152];unsigned char version;};
struct Record_1400670E0{char aData[0x1fc];};
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
int sub_0000000140239B60(Unit*,int); // 0x0000000140239B60
extern const int g_000000014163C810[]; // 0x000000014163C810
inline MonsterData* Monster(Unit* unit){if(unit->type==1)return unit->monster;return nullptr;}
// 0x0000000140250150
int sub_0000000140250150(Unit* unit,int advance){D2_ASSERT(unit);int mode=unit->mode;int current,previous;if(advance){current=(mode==14?unit->alternateFrame:unit->frame)>>8;auto monster=Monster(unit);previous=monster->lastFrame;monster->lastFrame=current;if(!unit->transition)return -1;if(previous!=-1)goto scan;unsigned char transition=unit->transition,one=1,two=2;/* non-original byte equality boundaries retain explicit event-state comparisons. */if(memcmp(&transition,&one,1)==0)goto found;if(memcmp(&transition,&two,1)!=0)return -1;}found:{int offset=g_000000014163C810[mode];if(!offset)return -1;auto record=sub_00000001400670E0(unit->version,unit->id);return *(short*)((char*)record+offset);}scan:for(int frame=previous+1;frame<=current;++frame){unsigned event=sub_0000000140239B60(unit,frame);if(event-1<=1)goto found;}return -1;}
