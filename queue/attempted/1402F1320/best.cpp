struct Unit;struct Skill;
Unit* sub_00000001402F00D0(Skill*,int,int); // 0x00000001402F00D0
void sub_00000001402EFC30(Unit*); // 0x00000001402EFC30
void sub_00000001402C9AF0(Unit*); // 0x00000001402C9AF0
struct Info{char gap[0x10];unsigned flags;};struct State{void* prefix;int flags;char gapC[0x14];State* next;};
struct Skill{State* states;char gap8[0x38];Info* info;Skill* next;char gap50[0x14];int order;};struct List{char prefix[0x10];Skill* first;};
inline unsigned long long Eligibility(const Info* p){unsigned long long value=p->flags;return ~(value>>1);}
inline int Prepare(Unit* unit){if(unit){sub_00000001402EFC30(unit);sub_00000001402C9AF0(unit);return 1;}return unit!=nullptr;}
// Inferred ordered skill selection; byte eligibility extraction preserves observed inverted flag width, preparation keeps actual two side-effect calls.
// 0x00000001402F1320
Skill* sub_00000001402F1320(List* self){Skill* best=nullptr;for(auto skill=self->first;skill;skill=skill->next){if(best&&skill->order>=best->order)continue;if(!(Eligibility(skill->info)&1))continue;auto state=skill->states;for(;state&&state->flags!=1;state=state->next){}if(state)continue;if(Prepare(sub_00000001402F00D0(skill,1,0)))best=skill;}return best;}









