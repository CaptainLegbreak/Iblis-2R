#include "D2Assert.h"
struct Skills_14033E6B0{void* unknown;void* left;void* right;};
struct Unit_14033E6B0{char unknown[0x100];Skills_14033E6B0* skills;};
int sub_000000014033E4C0(void*,Unit_14033E6B0*,int,int,int,void*); // 0x000000014033E4C0
inline void* LeftSkill_14033E6B0(Unit_14033E6B0* unit){D2_ASSERT(unit);return unit->skills->left;}
inline void* RightSkill_14033E6B0(Unit_14033E6B0* unit){D2_ASSERT(unit);return unit->skills->right;}
// non-original: inferred two real null-asserting skill getters and selected-skill dispatch.
// 0x000000014033E6B0
int sub_000000014033E6B0(void* context,Unit_14033E6B0* unit,int a,int b,int left){
 void* selected;
 if(left)selected=LeftSkill_14033E6B0(unit);else selected=RightSkill_14033E6B0(unit);
 if(selected)return sub_000000014033E4C0(context,unit,a,b,1,selected);
 return 1;
}
