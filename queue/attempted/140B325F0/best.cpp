#include <intrin.h>
struct _RTL_SRWLOCK{void*Ptr;};extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Block{int refs;unsigned used;unsigned long long unknown;};struct AllocationHeader{unsigned prefix,offset;unsigned long long unknown;};
using FreeEntry=void(*)(void*,Block*,unsigned long long,unsigned long long,bool,void*,int);
struct Registry_140B36D20{void*prefix;FreeEntry free;void*context;};
Registry_140B36D20* sub_0000000140B2F040(); // 0x0000000140B2F040
struct Owner{Block*first;Block*current;long volatile count;unsigned pad;_RTL_SRWLOCK lock;void sub_0000000140B325F0(char*);};
// non-original: ordinary block-disposal boundary groups the actual unlock, allocator free and owner count update.
inline void DisposeBlock(Owner*self,Block*block){ReleaseSRWLockExclusive(&self->lock);auto registry=sub_0000000140B2F040();registry->free(registry->context,block,0,0,false,nullptr,0);_InterlockedExchangeAdd(&self->count,-1);}
// Inferred arena block release; physical offset word beforeallocation locates actual block header.
// 0x0000000140B325F0
void Owner::sub_0000000140B325F0(char*memory){auto self=this;auto header=reinterpret_cast<AllocationHeader*>(memory)-1;auto block=reinterpret_cast<Block*>(reinterpret_cast<char*>(header)-header->offset)-1;AcquireSRWLockExclusive(&self->lock);if((block->refs+=-1)==0){auto current=self->current;if(block==current){current->used=0;}else{if(self->first==block)self->first=current;DisposeBlock(self,block);return;}}ReleaseSRWLockExclusive(&self->lock);}



