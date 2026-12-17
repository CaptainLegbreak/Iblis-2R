#include <new>
#include <utility>
using Size=unsigned long long;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_901330{virtual void Slot0();virtual void*Allocate(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct List_901330{void*lock;void**data;Size size;Size capacity:63;Size notOwned:1;};
// non-original explicit physical address-index view of the referenced input home, preserving the observed alias-safe append check without subtracting pointers to unrelated C++ arrays.
static __forceinline void Append_901330(List_901330*self,void*&&value){auto data=self->data;Size index=static_cast<__int64>(reinterpret_cast<Size>(&value)-reinterpret_cast<Size>(data))>>3;
 if(self->size==self->capacity){Size required=self->capacity+1;if(required>self->capacity){Size increment=(self->capacity>>1);if(self->capacity+increment<required)increment=1;Size grown=self->capacity+increment;self->capacity=grown;
 auto a=reinterpret_cast<Allocator_901330*>(sub_0000000140BB4BD0());auto next=static_cast<void**>(a->Allocate(grown*sizeof(void*),16));auto first=self->data;auto last=first+self->size;auto out=next;while(first!=last){new(out)void*(*first);++first;++out;}
 if(!self->notOwned){auto old=self->data;auto allocator=reinterpret_cast<Allocator_901330*>(sub_0000000140BB4BD0());allocator->Free(old);}self->notOwned=0;self->data=next;data=next;
 }}auto dest=data+self->size;void*const&selected=index<self->size?data[index]:value;*dest=selected;++self->size;}

// 0x0000000140901330
void sub_0000000140901330(List_901330*self,void*value){AcquireSRWLockExclusive(self);Append_901330(self,std::move(value));ReleaseSRWLockExclusive(self);}



