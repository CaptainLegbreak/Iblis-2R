// blz chained_hash_table operator[] for a map from an int to a hash table: finds the key, or adds a node at the head
// of its bucket holding an empty table (8 buckets, load factor 1), rehashing to twice the buckets when the map gets
// too full. Returns the value.
using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
#include <new>
struct BlzIntHashNode;
struct BlzIntHashTable{U64 nBucketCount;BlzIntHashNode**ppBuckets;U64 nSize;float fMaxLoadFactor;};
void sub_0000000140086A40_Rehash(BlzIntHashTable*,U64); // 0x0000000140086A40
// The value: an empty table of 8 buckets.
// non-original: the bucket pointer and size as one member, whose body clears the size first (store order).
struct Buckets_1408A16B0{void*ppBuckets;U64 nSize;Buckets_1408A16B0(){nSize=0;ppBuckets=nullptr;}};
struct InnerTable_1408A16B0{U64 nBucketCount=8;Buckets_1408A16B0 tBuckets;float fMaxLoadFactor=1.0f;};
struct Node_1408A16B0{Node_1408A16B0*pNext;int nKey;InnerTable_1408A16B0 tValue;};
inline U64 Hash(long long key){U64 h=key;h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
inline Node_1408A16B0** Find(Node_1408A16B0**link,int key){while(auto node=*link){if(key==node->nKey)break;link=&node->pNext;}return link;}
// 0x00000001408A16B0
InnerTable_1408A16B0* sub_00000001408A16B0(BlzIntHashTable*self,const int*key){if(!self->ppBuckets)sub_0000000140086A40_Rehash(self,self->nBucketCount);auto bucket=(Node_1408A16B0**)&self->ppBuckets[Hash(*key)&(self->nBucketCount-1)];auto link=Find(bucket,*key);auto found=*link;if(!found){auto allocator=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto allocate=allocator->table->allocate;found=new(allocate(allocator,0x30,16))Node_1408A16B0{*bucket,*key,InnerTable_1408A16B0()};*bucket=found;++self->nSize;if((float)self->nSize/(float)self->nBucketCount>self->fMaxLoadFactor)sub_0000000140086A40_Rehash(self,self->nBucketCount*2);}return &found->tValue;}
