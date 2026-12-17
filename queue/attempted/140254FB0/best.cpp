// Non-original minimal changed-key list prefix; shared stat array and packet sender declarations follow actual254220/33BC50 sources.
struct Stat{unsigned packed;int value;};struct StatArray{Stat* data;unsigned long long size;};struct List{char pad[0x1c];int flags;char p20[0x10];StatArray stats;char p40[0xc0];int* changed;unsigned long long count;};struct Unit{char pad[0x88];List* stats;};
Stat* sub_0000000140250C10(StatArray*,unsigned); // 0x0000000140250C10
void sub_000000014033BC50(Unit*,unsigned short,int,Unit*,unsigned short); // 0x000000014033BC50
// 0x0000000140254FB0
void sub_0000000140254FB0(Unit* unit,Unit* target){if(!unit)return;if(!target)return;auto list=unit->stats;if(!list||list->flags>=0)return;auto current=list->changed;auto end=current+list->count;for(;current!=end;++current){int key=*current;auto found=sub_0000000140250C10(&list->stats,key);int value;if(!found){value=0;key>>=16;}else{value=found->value;key=(short)(found->packed>>16);}sub_000000014033BC50(unit,(unsigned short)key,value,target,0);}}

