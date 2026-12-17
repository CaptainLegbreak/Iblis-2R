struct Ai_14046FA30{char unknown[0x60];void* target;int skill,flags;};
struct MonsterData_14046FA30{char unknown[0x38];Ai_14046FA30* ai;};
struct Unit_14046FA30{unsigned type,id;char gap8[4];int mode;MonsterData_14046FA30* data;char gap18[0x10C];unsigned flags,flagsEx;};
bool sub_0000000140284120(Unit_14046FA30*,bool,bool,bool,bool); // 0x0000000140284120
inline int Dead_14046FA30(Unit_14046FA30* unit){switch(unit->type){case 0:return unit->mode==0||unit->mode==17;case 1:return unit->mode==0||unit->mode==12;default:return unit->flagsEx&0x4000000;}}
inline Ai_14046FA30* Ai_14046FA30_Get(Unit_14046FA30* unit){return unit->data?unit->data->ai:nullptr;}
inline bool TestFlags_14046FA30(Unit_14046FA30* unit,bool flag){return sub_0000000140284120(unit,flag,flag,flag,flag);}
// Inferred active-monster action predicate; generic dead-mode helper retained separately from monster AI condition.
// 0x000000014046FA30
int sub_000000014046FA30(void*,Unit_14046FA30* unit){if(!unit||unit->type!=1)return 0;if(!sub_0000000140284120(unit,1,1,true,true))return 0;if(unit->flags&0x10000)return 0;unsigned type=unit->type;if(type==0){if(unit->mode==0||unit->mode==17)return 0;return 1;}if(type==1){if(unit->mode==0||unit->mode==12)return 0;}else if(unit->flagsEx&0x4000000)return 0;if(type==1){auto ai=Ai_14046FA30_Get(unit);if(ai->target&&ai->skill!=-1&&ai->flags==0)return 0;}return 1;}
