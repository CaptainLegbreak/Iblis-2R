// Fullprimary SUnitDmg.cpp672 RemoveShatterState +Cold394230 callback-address proof.
// Modern FOUR-input dataset/unit/state/list callback ABI independently supplied by refs/unpaired140213000.cpp17/30 and many other permitted ordinary parents.
struct StatList;
struct D2UnitStrc{int type;char gap4[8];int mode;char gap10[0x114];unsigned flags,flagsEx;};
void sub_000000014029D1C0(D2UnitStrc*,int,int); // 0x14029D1C0
int sub_000000014029D850(D2UnitStrc*,int); // 0x14029D850
void sub_000000014027FE50(D2UnitStrc*,const char*,int); // 0x14027FE50
// Complete actual SUNIT_IsDead INT-result source; modernnonactor deathbit preserved, no bool normalization.
inline int Dead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(!u->mode||u->mode==17)return 1;return 0;case 1:if(!u->mode||u->mode==12)return 1;return 0;default:return u->flagsEx&0x4000000;}}
// 0x140393D10
void SUNITDMG_RemoveShatterState(unsigned char dataset,D2UnitStrc*u,int state,StatList*list){if(Dead(u)&&sub_000000014029D850(u,state))return;sub_000000014029D1C0(u,state,0);if(!Dead(u))sub_000000014029D1C0(u,107,0);sub_000000014027FE50(u,".\\UNIT\\SUnitDmg.cpp",0);}
