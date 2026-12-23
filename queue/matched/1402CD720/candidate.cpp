#include "D2Assert.h"
struct D2UnitStrc {int type;int classId;unsigned id;};
struct D2StatListStrc {char pad00[0x20];int state;};
struct StatList;
StatList* sub_0000000140254C70(D2UnitStrc*unit,int state,unsigned mask);   // 0x0000000140254C70
D2StatListStrc* AllocState(unsigned nFlags, unsigned nTimeout, int nType, unsigned nId);   // 0x0000000140253420
void Merge(D2UnitStrc*,D2StatListStrc*,int); // 0x0000000140253E30
inline unsigned GetUnitId(D2UnitStrc* p){if(!p)return -1;return p->id;}
inline void SetState(D2StatListStrc* p,int state){if(p)p->state=state;}
// Find or allocate the item's state/flag stat-list, attaching newly allocated lists to selected owner.
// 0x00000001402CD720
D2StatListStrc* sub_00000001402CD720(D2UnitStrc* owner,D2UnitStrc* fallback,int state,int flags){
 D2StatListStrc* list;
 if(owner){list=((D2StatListStrc*)sub_0000000140254C70(owner, state, flags));if(!list){list=AllocState(flags, 0, 4, owner->id);Merge(owner,list,1);SetState(list,state);}}
 else{list=((D2StatListStrc*)sub_0000000140254C70(fallback, state, flags));if(!list){list=AllocState(flags, 0, 4, GetUnitId(fallback));Merge(fallback,list,1);SetState(list,state);}}
 D2_ASSERT(list);return list;
}
