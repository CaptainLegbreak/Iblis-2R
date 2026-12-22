#include "D2Assert.h"
// Non-original minimal stat-list views, selecting the existing extended array via the signed flags word.
struct Stat{unsigned packed;int value;};struct Array{Stat* data;unsigned long long size;};struct List{char p[0x1c];int flags;int state;char p24[0xc];Array stats;char p40[0x28];List* next;char p70[0x60];List* children;};struct Unit{char p[0x88];List* stats;};struct Pair{int state,value;};struct Output;
struct Pair_140256910;
struct Vector_140256910
{
    void PushBack(const Pair_140256910& nValue);   // 0x0000000140256910
};
// 0x0000000140254B90
void sub_0000000140254B90(Unit* unit,int stat,Output* output){D2_ASSERT(unit);auto list=unit->stats;if(!list||list->flags>=0)return;stat<<=16;for(list=list->children;list;list=list->next){auto array=(Array*)((char*)&list->stats+(((long long)list->flags>>63)&0xb8));auto end=array->data+array->size;for(auto current=array->data;current!=end;++current){if(current->packed==(unsigned)stat&&current->value){Pair pair{list->state,current->value};((Vector_140256910*)output)->PushBack(*(const Pair_140256910*)(&pair));}}}}
