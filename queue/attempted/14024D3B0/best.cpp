// iblis: std:c++17
// Header-light standard placement-new definition: pinned stock include environment lacks crtdbg.h; no flags/settings/check changes.
inline void*operator new(unsigned long long,void*p)noexcept{return p;}
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Actual source-correlated ActInfo140 layout from independently reconstructed ordinary loader parent.
struct ActInfo{int town,start,maxNpc;short classStart,padE,classEnd,pad12;int wanderingStart,wanderingRange,populateChance,regionTotal,populateRandom;char commonCof[64];int waypoints[9];};
static_assert(sizeof(ActInfo)==140,"actual row extent");
inline void* AllocateRows(unsigned long long bytes){auto allocator=sub_0000000140BB4BD0();return allocator->Alloc(bytes,16);}
// non-original: begin the trivial destination lifetime before its ordinary POD assignment; this keeps construction and assignment semantics explicit.
inline ActInfo* CopyRange(ActInfo* first,ActInfo* last,ActInfo* destination){while(first!=last){new(destination) ActInfo;*destination=*first;++first;++destination;}return destination;}
struct Array {ActInfo* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;void AssignMove(Array&);};
// Actual63-bit capacity plus high not-owned flag view, as proved by existing row-vector/container specializations.
// Move owning storage; copy borrowed storage into an owned allocation.
// 0x000000014024D3B0
void Array::AssignMove(Array& source){
 Array*self=this;Array*other=&source;
 if(!other->notOwned){auto data=other->data;self->notOwned=0;self->data=data;self->size=other->size;self->capacity=other->capacity;other->data=nullptr;other->size=0;other->capacity=0;}
 else{self->size=0;auto first=other->data;auto last=first+other->size;unsigned long long count=last-first;if(count>self->capacity||!self->notOwned){self->data=static_cast<ActInfo*>(AllocateRows(count*sizeof(ActInfo)));self->capacity=count;self->notOwned=0;}CopyRange(first,last,self->data);self->size=count;}
}
