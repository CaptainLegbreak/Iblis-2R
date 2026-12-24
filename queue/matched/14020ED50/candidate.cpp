#include "D2Assert.h"
// Non-original minimal stat-list views, selecting the existing extended array via the signed flags word.
struct Stat{unsigned packed;int value;};struct Array{Stat* data;unsigned long long size;};struct List{char p[0x1c];int flags;int state;char p24[0xc];Array stats;char p40[0x28];List* next;char p70[0x20];List* children;};struct Unit{char p[0x88];List* stats;};struct Pair{int state,value;};struct Output;
struct Pair_140210040;
struct Vector_140210040
{
    void PushBack(const Pair_140210040& nValue);   // 0x0000000140210040
};
// 0x000000014020ED50
void sub_000000014020ED50(Unit* unit,int stat,Output* output){D2_ASSERT(unit);auto list=unit->stats;if(!list||list->flags>=0)return;stat<<=16;for(list=list->children;list;list=list->next){auto array=(Array*)((char*)&list->stats+(((long long)list->flags>>63)&0x78));auto end=array->data+array->size;for(auto current=array->data;current!=end;++current){if(current->packed==(unsigned)stat&&current->value){Pair pair{list->state,current->value};((Vector_140210040*)output)->PushBack(*(const Pair_140210040*)(&pair));}}}}
