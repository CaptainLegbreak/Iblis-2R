#include "D2Assert.h"
struct Skill{char a[0x24];int count,unused28,lookupB,lookupA;};struct Skills{char a[0x18];Skill*used;};
struct D2UnitStrc{char a[0x4C];unsigned frame,frameCopy;char a54[0x10];int frameCount;char a68[0x98];Skills*skills;char a108[0xB5];unsigned char version;};
struct Record_1401B7560{char a[0x1B8];int firstFrame;};Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
struct Unit;
Unit*sub_0000000140067470(int,int); // 0x140067470
// Known ordinary client lookup remains opaque unchanged; no protected implementation read or reconstructed.
int sub_000000014023C6E0(D2UnitStrc*,Unit*,int,int); // 0x14023C6E0
// Complete primary MeleeRange role, all four actual modern inputs retained (extra trailing0 meaning unrecovered).
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
__forceinline void Frame(D2UnitStrc*u,int frame){const auto value=(u->frame&0xFF)+(frame<<8);u->frame=value;u->frameCopy=value;}
// non-original next-whole-frame snapshot before sequence Frame setter; distinct fields, identical bits with defined unsigned final shift.
// Full primary SkillsMon.cpp505 RepeatOnTarget; actual current lookup words30/2C, postdecrement old-count test and whole-frame count increment are explicit version-local deltas, not claimed classic-equivalent.
// 0x14017F0D0
int sub_000000014017F0D0(D2UnitStrc*u,int id,int level){auto row=sub_0000000140067390(Version(u),id);if(!row)return 0;auto skill=Used(u);if(!skill)return 0;auto target=sub_0000000140067470(skill->lookupA,skill->lookupB);if(!target){skill->count=0;return 0;}if(!sub_000000014023C6E0(u,target,0,0))return 0;if(skill->count--<=0)return 0;const int nextFrames=(u->frameCount>>8)+1;Frame(u,row->firstFrame);u->frameCount=static_cast<int>(static_cast<unsigned>(nextFrames)<<8);return 1;}
