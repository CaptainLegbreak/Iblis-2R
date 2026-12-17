inline void* operator new(unsigned __int64,void* p)noexcept{return p;}
struct Array_1407E47E0{void* pData;unsigned int nSize,nCapacity;};
bool sub_00000001407E47E0(Array_1407E47E0*,unsigned int); // 0x00000001407E47E0
struct Record_140EFF590{char data[24];};
void sub_0000000140F00350(Record_140EFF590*); // 0x0000000140F00350
// non-original: inferred paged slot owner and ordinary append-allocation model.
struct Owner_140EFF590 {Record_140EFF590** pages;char unknown08[0x10];unsigned int live;char gap1C[4];Array_1407E47E0 freeSlots;};
// 0x0000000140EFF590
void sub_0000000140EFF590(Owner_140EFF590* self,unsigned int index){
 unsigned int old=self->freeSlots.nSize,next=old+1;
 bool ready=true;
 if(old>=self->freeSlots.nCapacity){unsigned int capacity;if(!next)capacity=next+8;else{capacity=next+8+(next>>1);if(capacity<next)ready=false;}if(ready)ready=sub_00000001407E47E0(&self->freeSlots,capacity);}
 if(ready){self->freeSlots.nSize=next;new((unsigned int*)self->freeSlots.pData+old)unsigned int(index);}
 auto record=&self->pages[(unsigned __int64)index>>7][index&127];sub_0000000140F00350(record);--self->live;
}

