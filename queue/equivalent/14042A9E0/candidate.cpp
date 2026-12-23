struct State_14042A9E0; struct Args;
// iblis: differs the callee reads both arguments (rcx+0x8 and rdx+0x18 at 0x14036B200), so it takes the state and the args
void sub_000000014036B1F0(State_14042A9E0* state,Args* args); // 0x000000014036B1F0
struct Unit{char pad[8];int id;};
struct Args{char pad[0x18];Unit* unit;};
struct List{int ids[32];unsigned short count;void Remove(int id){for(int i=0;i<count;++i)if(ids[i]==id){if(i!=count-1)ids[i]=ids[count-1];--count;break;}}};
struct State_14042A9E0{char pad[0x20];List first;List second;List third;};
// 0x000000014042A9E0
void sub_000000014042A9E0(State_14042A9E0* state,Args* args)
{
    sub_000000014036B1F0(state,args);
    int id=-1;
    if(args->unit)id=args->unit->id;
    state->first.Remove(id);
    state->second.Remove(id);
    state->third.Remove(id);
}
