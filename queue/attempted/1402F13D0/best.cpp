struct Unit;struct Skill;
Unit* sub_00000001402F00D0(Skill*,int,int); // 0x00000001402F00D0
void sub_00000001402EFC30(Unit*); // 0x00000001402EFC30
void sub_00000001402C9AF0(Unit*); // 0x00000001402C9AF0
struct Info{char gap[0x10];unsigned flags;};struct State{void* prefix;int flags;char gapC[0x14];State* next;};
struct Skill{State* states;char gap8[0x38];Info* info;Skill* next;char gap50[0x10];int order;};struct List{char prefix[0x10];Skill* first;};
inline unsigned Eligibility(const Info* p){unsigned long long value=p->flags;return static_cast<unsigned>(~(value>>1));}
inline int Prepare(Unit* unit){int success=unit!=nullptr;if(unit){sub_00000001402EFC30(unit);sub_00000001402C9AF0(unit);success=true;}return success;}
// Inferred ordered skill selection; byte eligibility extraction preserves observed inverted flag width, preparation keeps actual two side-effect calls.
// 0x00000001402F13D0
Skill* sub_00000001402F13D0(List* self){Skill* best=nullptr;for(auto skill=self->first;skill;skill=skill->next){if(best&&skill->order>=best->order)continue;if(!(Eligibility(skill->info)&1))continue;auto state=skill->states;for(;state&&state->flags;state=state->next){}if(state)continue;if(Prepare(sub_00000001402F00D0(skill,0,0)))best=skill;}return best;}


