#include <cstring>
#include <intrin.h>
// Non-original physical ABI view: generic rehash shares the observed header and node next/key prefix across mapped-value instantiations; its canonical declaration is retained. Allocator slot has the observed allocate(this,bytes,alignment) contract.
// iblis: std:c++17
using Size=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;
struct AllocatorTable{void(*slot0)();void*(*allocate)(Allocator*,Size,Size);};
struct Allocator{const AllocatorTable*table;};
// Value-initialised: zeroed as a whole, then each member by its own initialiser. The link kept both; the barrier (non-original) shows it.
struct Info_88AEA0 { void*volatile a;int b;bool c,d;int e;void*volatile f; void Zero(){ const __m128 z=_mm_setzero_ps();_mm_storeu_ps((float*)this,z);_mm_storeu_ps((float*)this+4,z); } };
struct Value_88AEA0 { Info_88AEA0 info; Size g; Value_88AEA0(){ info.Zero(); ; info.a=nullptr; *(unsigned short *)&info.c=0; info.e=0; info.f=nullptr; g=0; } };
struct Node_88AEA0{Node_88AEA0*next;int key;Value_88AEA0 value;};
struct BlzIntHashTable;
void sub_0000000140097090_Rehash(BlzIntHashTable*,Size); // 0x0000000140097090
// iblis: differs This instantiation has the same hash-table header and signed-int key, but a 24-byte mapped value rather than the canonical int mapped value.
struct Map_88AEA0{Size bucketsCount;Node_88AEA0**buckets;Size count;float maxLoad;};
#include <new>
static inline Size Hash_88AEA0(long long key){Size h=key;h=(h^(h>>33))*0xFF51AFD7ED558CCDull;h=(h^(h>>33))*0xC4CEB9FE1A85EC53ull;return h^(h>>33);}
static inline void Rehash_88AEA0(Map_88AEA0*p,Size n){sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(p),n);}
static __forceinline Node_88AEA0** Locate_88AEA0(Node_88AEA0**link,int key){Node_88AEA0*node=*link;while(node){if(key==node->key)break;link=&node->next;node=node->next;}return link;}
static __forceinline Node_88AEA0* FindOrInsert_88AEA0(Map_88AEA0*self,const int*key){
 if(!self->buckets)Rehash_88AEA0(self,self->bucketsCount);
 Node_88AEA0**bucket=&self->buckets[Hash_88AEA0(*key)&(self->bucketsCount-1)];
 Node_88AEA0**link=Locate_88AEA0(bucket,*key);

 if(!*link){
 auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
 auto allocate=allocator->table->allocate;
 auto m=static_cast<Node_88AEA0*>(allocate(allocator,sizeof(Node_88AEA0),16)); auto node=reinterpret_cast<Node_88AEA0*>(reinterpret_cast<Size>(m)|0);
 node->next=*bucket;node->key=*key;
 new((char*)node+16)Value_88AEA0;
 *bucket=node;++self->count;
 if(float(self->count)/float(self->bucketsCount)>self->maxLoad)Rehash_88AEA0(self,self->bucketsCount*2);
 return node;
 }return *link;
}




// 0x0000000140912E60
Value_88AEA0* sub_0000000140912E60(Map_88AEA0*self,const int*key){return &FindOrInsert_88AEA0(self,key)->value;}









