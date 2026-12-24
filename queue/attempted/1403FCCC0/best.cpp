// Full verified93847 unpaired140570650 modern used-skill counter body plus actual item/inventory helpers.
#include "D2Assert.h"
struct D2GameStrc;
struct UsedSkill{char gap[0x24];int count;};
struct SkillList{char gap[0x18];UsedSkill* used;};
struct ItemData{char gap[0x18];unsigned flags;};
struct D2UnitStrc{int type,classId,id,mode;ItemData* itemData;char gap18[0xe8];SkillList* skills;char gap108[0x1c];unsigned flags;};
struct Inventory{unsigned signature;};struct Grid{char gap[0x18];D2UnitStrc** slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x00000001418A6950
Grid* sub_000000014023E110(Inventory*,int,GridInfo*); // 0x000000014023E110
// Same actual component lookup ABI/fullbody-role as validated equipped-item286B70; no old generic grid omission.
Inventory* sub_0000000140236970(D2UnitStrc*); // 0x0000000140236970
// iblis: differs actual fullsubmitted inventorygetter canonicalpointer return, same ordinaryunit prefix.
int sub_000000014022CD00(void*,int); // 0x000000014022CD00
int sub_00000001403FC980(D2GameStrc*,D2UnitStrc*,int,int); // 0x00000001403FC980
// Complete primary TigerStrike/RoyalStrike charge role, actual four args opaque unchanged.
inline UsedSkill* FromList(SkillList*p){if(!p)return nullptr;return p->used;}
inline UsedSkill* Used(D2UnitStrc*u){D2_ASSERT(u);return FromList(u->skills);}
inline D2UnitStrc* Body(Inventory*p,int slot){if(p->signature!=0x1020304)return nullptr;auto grid=sub_000000014023E110(p,0,&g_GridInfo);if(!grid)return nullptr;return grid->slots[slot];}
inline ItemData* ItemDataByType(D2UnitStrc*u){if(!u||u->type!=4)return nullptr;return u->itemData;}
inline unsigned ItemFlag(D2UnitStrc*u,unsigned flag){if(auto data=ItemDataByType(u))return data->flags&flag;return 0;}
inline int CanEquip(D2UnitStrc*u){if(u)return !ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);return 0;}
inline void Flag40(D2UnitStrc*u,int set){D2_ASSERT(u);if(u){unsigned flags=u->flags;if(set)u->flags=flags|0x40;else u->flags=flags&~0x40u;}}
// 0x00000001403FCCC0
int sub_00000001403FCCC0(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto used=Used(u);if(!used)return 0;int hits=used->count;bool even=(hits&1)==0;used->count=hits+1;auto inv=sub_0000000140236970(u);if(inv){auto right=Body(inv,4);auto left=Body(inv,5);if(right==left||!right||!left||!CanEquip(right)||!CanEquip(left)||!sub_000000014022CD00(right,45)||!sub_000000014022CD00(left,45)){Flag40(u,1);sub_00000001403FC980(g,u,skill,level);return 1;}}Flag40(u,!even);sub_00000001403FC980(g,u,skill,level);return 1;}
