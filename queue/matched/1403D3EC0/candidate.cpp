using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original: physical allocator-slot ABI view preserves canonical accessor declaration.
#include <new>
struct BlzIntHashNode{BlzIntHashNode*pNext;int nKey,nValue;};
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};
void sub_0000000140086A40_Rehash(BlzIntHashTable*,U64); // 0x0000000140086A40
// iblis: differs Uses actual verified097090 BlzIntHashTable definition/prototype; folded-address alias0086D30 older Hash_14054D2D0 is the same bucket/header ABI prefix.
inline U64 Hash(long long key){U64 h=key;h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
// non-original: ordinary lookup boundary returns the actual next-link address; no storage or accesses added.
inline BlzIntHashNode** Find(BlzIntHashNode**link,int key){while(auto node=*link){if(key==node->nKey)break;link=&node->pNext;}return link;}
// 0x00000001403D3EC0
int* sub_00000001403D3EC0(BlzIntHashTable*self,const int*key){if(!self->ppBuckets)sub_0000000140086A40_Rehash(self,self->nBucketCount);auto bucket=&self->ppBuckets[Hash(*key)&(self->nBucketCount-1)];auto link=Find(bucket,*key);auto found=*link;if(!found){auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto allocate=allocator->table->allocate;found=new(allocate(allocator,16,16))BlzIntHashNode{*bucket,*key,0};*bucket=found;++self->nSize;if((float)self->nSize/(float)self->nBucketCount>self->fMaxLoadFactor)sub_0000000140086A40_Rehash(self,self->nBucketCount*2);}return &found->nValue;}
