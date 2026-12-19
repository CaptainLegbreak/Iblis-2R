// iblis: std:c++17
// Header-light standard placement-new definition: pinned stock include environment lacks crtdbg.h; no flags/settings/check changes.
inline void*operator new(unsigned long long,void*p)noexcept{return p;}
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Actual source-correlated Level404 layout from independently reconstructed ordinary loader parent.
struct Level{char beforeGroup[8];int group;char toCounts[55];unsigned char normalCount,nightCount,uniqueCount;short normal[25],night[25],unique[25];char remainder[184];};
static_assert(sizeof(Level)==404,"actual row extent");
inline void* AllocateRows(unsigned long long bytes){auto allocator=sub_0000000140BB4BD0();return allocator->Alloc(bytes,16);}
// non-original: begin the trivial destination lifetime before its ordinary POD assignment; this keeps construction and assignment semantics explicit.
inline Level* CopyRange(Level* first,Level* last,Level* destination){while(first!=last){new(destination) Level;*destination=*first;++first;++destination;}return destination;}
struct Array {Level* data;unsigned long long size,capacity;void AssignMove(Array&);};
// Move owning storage; copy borrowed storage into an owned allocation.
// 0x00000001402A4D90
void Array::AssignMove(Array& source){Array* self=this;Array* other=&source;const unsigned long long mask=0x7fffffffffffffffull;if((long long)other->capacity>=0){auto data=other->data;self->capacity&=mask;self->data=data;self->size=other->size;self->capacity=other->capacity&mask;other->data=nullptr;other->size=0;other->capacity&=~mask;}else{self->size=0;auto first=other->data;auto last=first+other->size;unsigned long long count=last-first;if((unsigned long long)count>(self->capacity&mask)||(long long)self->capacity>=0){self->data=static_cast<Level*>(AllocateRows(count*sizeof(Level)));self->capacity=count&mask;}CopyRange(first,last,self->data);self->size=count;}}

