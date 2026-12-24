#include "D2Assert.h"
struct Unit{unsigned type;int classId;char gap8[0x1b5];unsigned char version;};
struct Record{char gap[0x3f];unsigned char flags;char gap40[0x40];short type0,type1;char tail[0x178];};
struct MonsterInfo{char gap[0xc];int canUse;};
Record*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
// iblis: differs actual1FC-byte secondary monsterrecord, flag3F/types80/82 views only.
MonsterInfo*sub_000000014026DE80(unsigned char,int,int); // 0x000000014026DE80
// iblis: differs same ordinary MonsterInfo pointer as exact2994D0/3EFA90, consumed fieldC only.
void*sub_0000000140236970(Unit*); // 0x0000000140236970
// iblis: differs actual existing Unit identity, full weak inventorygetter remains opaque.
struct Tables{char gap[0x1370];int count;char gap1374[0xc];int words;char gap1384[4];unsigned*equivalence;};struct Slot{Tables*t;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs same actual16-byte bank, itemtypes count1370/stridewords1380/bits1388.
inline unsigned char Version(Unit*u){D2_ASSERT(u);if(u)return u->version;return 0;}
inline Record*MonsterRecord(Unit*u){return sub_00000001400670E0(Version(u),u->classId);}
inline bool MonsterCanEquip(Unit*u){if(u&&u->type==1){auto r=MonsterRecord(u);if(r&&(r->flags&1))return true;}if(u&&u->type==1){auto r=sub_000000014026DE80(Version(u),Version(u)!=1,u->classId);if(r&&r->canUse)return true;}return false;}
__forceinline int CheckType(unsigned char version,int type,int wanted){if(type<0)return 0;D2_ASSERT(version>=1&&version<=3);auto t=g_aDataTables[version].t;if(type<t->count&&wanted>=0&&wanted<t->count)return t->equivalence[type*t->words+(wanted>>5)]&(1u<<(wanted&31));return 0;}
// Complete primary Units3516 player capability +source-known modern NPC gear expansion. Recordflag/types and monsterinfo are named by consumed role only; no original fieldidentity claimed. Full itemtypeequivalence source Items2092/1080.
// 0x000000014023D330
int UNITS_CanDualWield(Unit*u){if(!u)return 0;int classId=u->classId;unsigned char version=Version(u);switch(u->type){case 0:switch(classId){case 4:case 6:return 1;default:return 0;}case 1:{auto record=sub_00000001400670E0(u->version,classId);int a,b;if(record){a=record->type0;b=record->type1;if(!a)a=45;if(!b)b=45;}else{a=-1;b=a;}int result=0;if(MonsterCanEquip(u)&&sub_0000000140236970(u)&&a!=-1&&b!=-1&&CheckType(version,a,45)&&CheckType(version,b,45))result=1;return result;}default:return 0;}}


