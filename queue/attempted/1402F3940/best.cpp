#include "D2Assert.h"
struct Skills_1402F3940{void* unknown;void* left;void* right;};
struct Unit_1402F3940{char unknown[0x100];Skills_1402F3940* skills;};
int sub_00000001402F3750(void*,Unit_1402F3940*,int,int,int,void*); // 0x00000001402F3750
inline void* LeftSkill_1402F3940(Unit_1402F3940* unit){D2_ASSERT(unit);return unit->skills->left;}
inline void* RightSkill_1402F3940(Unit_1402F3940* unit){D2_ASSERT(unit);return unit->skills->right;}
// non-original: inferred two real null-asserting skill getters and selected-skill dispatch.
// 0x00000001402F3940
int sub_00000001402F3940(void* context,Unit_1402F3940* unit,int a,int b,int left){
 void* selected;
 if(left)selected=LeftSkill_1402F3940(unit);else selected=RightSkill_1402F3940(unit);
 if(selected)return sub_00000001402F3750(context,unit,a,b,1,selected);
 return 1;
}
