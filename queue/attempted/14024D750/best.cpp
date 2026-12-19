// iblis: std:c++17
// Header-light standard placement-new definition: pinned stock include environment lacks crtdbg.h; no flags/settings/check changes.
inline void*operator new(unsigned long long,void*p)noexcept{return p;}
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Current PlayerClass52 source layout is proven by the complete exact LoadSomeTxts parent:
// Player Class ASCII47 at0 (48 bytes including terminator), code DWORD at48; vector stride52.
struct D2PlayerClassTxt {char name[48];unsigned int dwCode;};
static_assert(sizeof(D2PlayerClassTxt)==52,"actual current player-class row");
inline void* AllocateD2PlayerClassTxts(unsigned long long bytes){auto allocator=sub_0000000140BB4BD0();return allocator->Alloc(bytes,16);}
// non-original: begin the trivial destination lifetime before its ordinary POD assignment; this keeps construction and assignment semantics explicit.
inline D2PlayerClassTxt* CopyRange(D2PlayerClassTxt* first,D2PlayerClassTxt* last,D2PlayerClassTxt* destination){while(first!=last){new(destination) D2PlayerClassTxt;*destination=*first;++destination;++first;}return destination;}
struct Array {D2PlayerClassTxt* data;unsigned long long size,capacity;void AssignMove(Array&);};
// Move owning storage; copy borrowed storage into an owned allocation.
// 0x000000014024D750
void Array::AssignMove(Array& source){Array* self=this;Array* other=&source;const unsigned long long mask=0x7fffffffffffffffull;if((long long)other->capacity>=0){auto data=other->data;self->capacity&=mask;self->data=data;self->size=other->size;self->capacity=other->capacity&mask;other->data=nullptr;other->size=0;other->capacity&=~mask;}else{self->size=0;auto first=other->data;auto last=first+other->size;unsigned long long count=last-first;if((unsigned long long)count>(self->capacity&mask)||(long long)self->capacity>=0){self->data=static_cast<D2PlayerClassTxt*>(AllocateD2PlayerClassTxts(count*sizeof(D2PlayerClassTxt)));self->capacity=count&mask;}CopyRange(first,last,self->data);self->size=count;}}

