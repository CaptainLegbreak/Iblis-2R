#include "D2Assert.h"
struct Unit {int type;int classId;unsigned id;};
struct StatList {char pad00[0x20];int state;};
StatList* sub_0000000140254C70(Unit*,int,int); // 0x0000000140254C70
StatList* sub_0000000140253420(int,int,int,unsigned); // 0x0000000140253420
void sub_0000000140253E30(Unit*,StatList*,int); // 0x0000000140253E30
inline unsigned GetUnitId(Unit* p){if(!p)return -1;return p->id;}
inline void SetState(StatList* p,int state){if(p)p->state=state;}
// Find or allocate the item's state/flag stat-list, attaching newly allocated lists to selected owner.
// 0x00000001402CD720
StatList* sub_00000001402CD720(Unit* owner,Unit* fallback,int state,int flags){
 StatList* list;
 if(owner){list=sub_0000000140254C70(owner,state,flags);if(!list){list=sub_0000000140253420(flags,0,4,owner->id);sub_0000000140253E30(owner,list,1);SetState(list,state);}}
 else{list=sub_0000000140254C70(fallback,state,flags);if(!list){list=sub_0000000140253420(flags,0,4,GetUnitId(fallback));sub_0000000140253E30(fallback,list,1);SetState(list,state);}}
 D2_ASSERT(list);return list;
}
