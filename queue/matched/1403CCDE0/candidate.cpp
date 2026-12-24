void sub_000000014031FE00(); // 0x000000014031FE00
struct Unit{char pad[8];int id;};
struct Args{char pad[0x18];Unit* unit;};
struct List{int ids[32];unsigned short count;void Remove(int id){for(int i=0;i<count;++i)if(ids[i]==id){if(i!=count-1)ids[i]=ids[count-1];--count;break;}}};
struct State{char pad[0xE0];List second;List first;};
// 0x1403CCDE0
void sub_00000001403CCDE0(State* state,Args* args){sub_000000014031FE00();int id=-1;if(args->unit)id=args->unit->id;state->second.Remove(id);id=-1;if(args->unit)id=args->unit->id;state->first.Remove(id);}
