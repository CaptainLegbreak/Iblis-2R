#include "D2Assert.h"
struct D2UnitStrc {int type;int classId;unsigned id;};
struct D2StatListStrc {char pad00[0x20];int state;};
struct StatList;
StatList* sub_000000014020EE30(D2UnitStrc*unit,int state,unsigned mask);   // 0x000000014020EE30
D2StatListStrc* AllocState(unsigned nFlags, unsigned nTimeout, int nType, unsigned nId);   // 0x000000014020D7D0
void Merge(D2UnitStrc*,D2StatListStrc*,int); // 0x000000014020DFF0
inline unsigned GetUnitId(D2UnitStrc* p){if(!p)return -1;return p->id;}
inline void SetState(D2StatListStrc* p,int state){if(p)p->state=state;}
// Find or allocate the item's state/flag stat-list, attaching newly allocated lists to selected owner.
// 0x0000000140283DB0
D2StatListStrc* sub_0000000140283DB0(D2UnitStrc* owner,D2UnitStrc* fallback,int state,int flags){
 D2StatListStrc* list;
 if(owner){list=((D2StatListStrc*)sub_000000014020EE30(owner, state, flags));if(!list){list=AllocState(flags, 0, 4, owner->id);Merge(owner,list,1);SetState(list,state);}}
 else{list=((D2StatListStrc*)sub_000000014020EE30(fallback, state, flags));if(!list){list=AllocState(flags, 0, 4, GetUnitId(fallback));Merge(fallback,list,1);SetState(list,state);}}
 D2_ASSERT(list);return list;
}
