#include <intrin.h>
// non-original: packed physical widget prefix proves the unaligned pointer at544.
#pragma pack(push,4)
struct Widget_1404DE720 {virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void S5();virtual void S6();virtual void S7();virtual void S8();virtual void Enable(bool);virtual void Show(bool);virtual void S11();virtual void S12();virtual void S13();virtual void S14();virtual void S15();virtual void S16();virtual void S17();virtual void S18();virtual void Focus(void*);char p8[0x53c];void* context;};
#pragma pack(pop)
struct Items_1404DE720 {char p0[0x58];Widget_1404DE720** data;unsigned long long count;};
struct Selection_1404DE720 {char p0[0xd8];Items_1404DE720* items;char pe0[0x68];int index;__forceinline Widget_1404DE720* Current(){int n=index;auto a=items;if(n<0)return nullptr;if((unsigned)n>=a->count)return nullptr;return a->data[n];}};
struct State_1404DE720 {char p0[0xdc4];int mode;};
struct Owner_1404DE720 {char p0[0x168];Selection_1404DE720* selection;char p170[8];Widget_1404DE720* first;Widget_1404DE720* second;char p188[8];State_1404DE720* state;char p198[0x78];Widget_1404DE720* focus;char p218[0x14f8];int oldIndex;};
// 0x00000001404DE720
void sub_00000001404DE720(Owner_1404DE720* self,bool focus){
 auto state=self->state;auto first=self->first;
 if(state){int mode=state->mode;if(first&&self->selection&&self->selection->Current()){
 bool enabled=mode==0;first->Enable(enabled);self->first->Show(enabled);
 if(focus&&mode==0){auto selection=self->selection;if(selection){
 int n=selection->index;auto items=selection->items;
 // non-original: preserve the observed selected-container snapshot before validation on the focus path.
 _ReadWriteBarrier();
 if(n>=0&&(unsigned)n<items->count)if(auto current=items->data[n])current->Focus(current->context);
 }}}
 if(auto second=self->second){bool enabled=mode==1;second->Enable(enabled);self->second->Show(enabled);if(focus&&mode==1){if(auto current=self->focus)current->Focus(current->context);}}
 self->oldIndex=self->selection->index;
 }else {if(first){first->Enable(false);self->first->Show(false);}self->oldIndex=-1;}
}
