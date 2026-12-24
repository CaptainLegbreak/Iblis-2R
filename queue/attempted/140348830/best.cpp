// Fullprimary SUnitDmg.cpp672 RemoveShatterState +Cold394230 callback-address proof.
// Modern FOUR-input dataset/unit/state/list callback ABI independently supplied by refs/unpaired140213000.cpp17/30 and many other permitted ordinary parents.
struct StatList;
struct D2UnitStrc{int type;char gap4[8];int mode;char gap10[0x114];unsigned flags,flagsEx;};
void sub_00000001402554A0(D2UnitStrc*,int,int); // 0x1402554A0
int sub_0000000140255B30(D2UnitStrc*,int); // 0x140255B30
void sub_0000000140238EB0(D2UnitStrc*,const char*,int); // 0x140238EB0
// Complete actual SUNIT_IsDead INT-result source; modernnonactor deathbit preserved, no bool normalization.
inline int Dead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(!u->mode||u->mode==17)return 1;return 0;case 1:if(!u->mode||u->mode==12)return 1;return 0;default:return u->flagsEx&0x4000000;}}
// 0x140348830
void SUNITDMG_RemoveShatterState(unsigned char dataset,D2UnitStrc*u,int state,StatList*list){if(Dead(u)&&sub_0000000140255B30(u,state))return;sub_00000001402554A0(u,state,0);if(!Dead(u))sub_00000001402554A0(u,107,0);sub_0000000140238EB0(u,".\\UNIT\\SUnitDmg.cpp",0);}
