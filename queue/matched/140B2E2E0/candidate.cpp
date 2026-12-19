#include <atomic>
#include <new>
using U64=unsigned long long;
struct Allocator_140B2E440{virtual void Slot0();virtual void*Alloc(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Control_B2E2E0{virtual void Slot0();virtual void Destroy();std::atomic<unsigned>refs;};
struct Entry_140B2E440{U64 nKey;Control_B2E2E0*control;Entry_140B2E440(Entry_140B2E440&&other):nKey(other.nKey),control(other.control){other.control=nullptr;}~Entry_140B2E440(){auto old=control;if(old&&old->refs.fetch_sub(1)==1)old->Destroy();}};
struct Index_140B2E440{unsigned*pBuckets;Entry_140B2E440*pEntries;unsigned*pNext;Allocator_140B2E440*pAllocator;unsigned nBuckets,nCount,nCapacity;};
void sub_0000000140B2E440(Index_140B2E440*,unsigned); // 0x0000000140B2E440
// non-original observed index extension and shared-control value type; existing rebuild's key/header ABI retained.
// 0x0000000140B2E2E0
Entry_140B2E440*sub_0000000140B2E2E0(Index_140B2E440*self,unsigned bucket){unsigned old=self->nCount;if(old==self->nCapacity){unsigned capacity=self->nCapacity*2;if(!self->pBuckets)sub_0000000140B2E440(self,self->nBuckets);if(capacity<8)capacity=8;auto entries=static_cast<Entry_140B2E440*>(self->pAllocator->Alloc(U64(capacity)*16,16));auto next=static_cast<unsigned*>(self->pAllocator->Alloc(U64(capacity)*4,16));for(unsigned i=0;i<self->nCount;++i){new(entries+i)Entry_140B2E440(static_cast<Entry_140B2E440&&>(self->pEntries[i]));self->pEntries[i].~Entry_140B2E440();next[i]=self->pNext[i];}self->pAllocator->Free(self->pEntries);self->pAllocator->Free(self->pNext);self->pEntries=entries;self->nCapacity=capacity;self->pNext=next;}self->pNext[old]=self->pBuckets[bucket];self->pBuckets[bucket]=old;++self->nCount;return self->pEntries+old;}
