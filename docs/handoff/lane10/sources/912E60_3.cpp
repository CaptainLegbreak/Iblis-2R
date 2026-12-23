// Non-original physical ABI view: generic rehash shares the observed header and node next/key prefix across mapped-value instantiations; its canonical declaration is retained. Allocator slot has the observed allocate(this,bytes,alignment) contract.
// iblis: std:c++17
using Size=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;
struct AllocatorTable{void(*slot0)();void*(*allocate)(Allocator*,Size,Size);};
struct Allocator{const AllocatorTable*table;};
struct Part_912E60{Size a=0;int n8;bool bC=false,bD=false;int n10=0;Size p18=0;};
struct Value_912E60{Part_912E60 tPart;Size p20;Value_912E60():tPart(),p20(0){}};
struct Node_912E60{Node_912E60*next;int key;Value_912E60 value;};
struct BlzIntHashTable;
void sub_0000000140097090_Rehash(BlzIntHashTable*,Size); // 0x0000000140097090
// iblis: differs This instantiation has the same hash-table header and signed-int key, but a 40-byte mapped value rather than the canonical int mapped value.
struct Map_912E60{Size bucketsCount;Node_912E60**buckets;Size count;float maxLoad;};
#include <new>
static inline Size Hash_912E60(long long key){Size h=key;h=(h^(h>>33))*0xFF51AFD7ED558CCDull;h=(h^(h>>33))*0xC4CEB9FE1A85EC53ull;return h^(h>>33);}
static inline void Rehash_912E60(Map_912E60*p,Size n){sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(p),n);}
static __forceinline Node_912E60** Locate_912E60(Node_912E60**link,int key){Node_912E60*node=*link;while(node){if(key==node->key)break;link=&node->next;node=node->next;}return link;}
static __forceinline Node_912E60* FindOrInsert_912E60(Map_912E60*self,const int*key){
 if(!self->buckets)Rehash_912E60(self,self->bucketsCount);
 Node_912E60**bucket=&self->buckets[Hash_912E60(*key)&(self->bucketsCount-1)];
 Node_912E60**link=Locate_912E60(bucket,*key);

 if(!*link){
 auto allocator=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
 auto allocate=allocator->table->allocate;
 auto node=static_cast<Node_912E60*>(allocate(allocator,sizeof(Node_912E60),16));
 node->next=*bucket;node->key=*key;new(&node->value)Value_912E60;
 *bucket=node;++self->count;
 if(float(self->count)/float(self->bucketsCount)>self->maxLoad)Rehash_912E60(self,self->bucketsCount*2);
 return node;
 }return *link;
}




// 0x0000000140912E60
Value_912E60* sub_0000000140912E60(Map_912E60*self,const int*key){return &FindOrInsert_912E60(self,key)->value;}









