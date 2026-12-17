struct Unit{char pad[8];int id;};
struct Args{char pad[0x18];Unit* unit;};
template<int N>struct List{int ids[N];unsigned short count;void Remove(int id){for(int i=0;i<count;++i)if(ids[i]==id){if(i!=count-1)ids[i]=ids[count-1];--count;break;}}};
struct Region{List<12> first,second;char pad[0x24];List<32> third;};
struct State{char pad[0x20];Region lists;};
// 0x140428B10
void sub_0000000140428B10(State* state,Args* args){int id=-1;if(args->unit)id=args->unit->id;state->lists.third.Remove(id);state->lists.second.Remove(id);state->lists.first.Remove(id);}
