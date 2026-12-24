struct Unit{char pad[8];int id;};
struct Args{char pad[0x18];Unit* unit;};
struct List{int ids[32];unsigned short count;void Remove(int id){for(int i=0;i<count;++i)if(ids[i]==id){if(i!=count-1)ids[i]=ids[count-1];--count;break;}}};
struct State{char pad[0x20];List first;char pad2[0x144];List second;};
// 0x14033C540
void sub_000000014033C540(State* state,Args* args){int id=-1;if(args->unit)id=args->unit->id;state->second.Remove(id);id=-1;if(args->unit)id=args->unit->id;state->first.Remove(id);}
