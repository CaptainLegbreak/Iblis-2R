struct Ai_1404242A0{char unknown[0x60];void* target;int skill,flags;};
struct MonsterData_1404242A0{char unknown[0x38];Ai_1404242A0* ai;};
struct Unit_1404242A0{unsigned type,id;char gap8[4];int mode;MonsterData_1404242A0* data;char gap18[0x10C];unsigned flags,flagsEx;};
bool sub_000000014023D130(Unit_1404242A0*,bool,bool,bool,bool); // 0x000000014023D130
inline int Dead_1404242A0(Unit_1404242A0* unit){switch(unit->type){case 0:return unit->mode==0||unit->mode==17;case 1:return unit->mode==0||unit->mode==12;default:return unit->flagsEx&0x4000000;}}
inline Ai_1404242A0* Ai_1404242A0_Get(Unit_1404242A0* unit){return unit->data?unit->data->ai:nullptr;}
inline bool TestFlags_1404242A0(Unit_1404242A0* unit,bool flag){return sub_000000014023D130(unit,flag,flag,flag,flag);}
// Inferred active-monster action predicate; generic dead-mode helper retained separately from monster AI condition.
// 0x00000001404242A0
int sub_00000001404242A0(void*,Unit_1404242A0* unit){if(!unit||unit->type!=1)return 0;if(!sub_000000014023D130(unit,1,1,true,true))return 0;if(unit->flags&0x10000)return 0;unsigned type=unit->type;if(type==0){if(unit->mode==0||unit->mode==17)return 0;return 1;}if(type==1){if(unit->mode==0||unit->mode==12)return 0;}else if(unit->flagsEx&0x4000000)return 0;if(type==1){auto ai=Ai_1404242A0_Get(unit);if(ai->target&&ai->skill!=-1&&ai->flags==0)return 0;}return 1;}
