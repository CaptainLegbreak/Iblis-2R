using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,data);}
#include <new>
struct BlzIntHashTable;struct Hash_1405BBDA0;
void sub_0000000140097090_Rehash(BlzIntHashTable*,U64); // 0x0000000140097090
bool sub_0000000140097CE0(Hash_1405BBDA0*); // 0x0000000140097CE0
struct Node_140430{Node_140430*next;int key;Node_140430(const int&k):next(nullptr),key(k){}};
struct Iterator_140430{Node_140430*node;Node_140430**bucket,**end;Iterator_140430(Node_140430*n,Node_140430**b,Node_140430**base,U64 count):node(n),bucket(b),end(base+count){}};struct Result_140430{Iterator_140430 iterator;bool inserted;Result_140430(Node_140430*n,Node_140430**b,Node_140430**base,U64 count,bool i):iterator(n,b,base,count),inserted(i){}};struct Set_140430{U64 bucketCount;Node_140430**buckets;U64 count;float load;Result_140430 sub_0000000140140430(const int&);};
static inline U64 Hash_140430(U64 h){h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
static __forceinline Node_140430**Locate_140430(Node_140430**link,int key){auto node=*link;while(node){if(key==node->key)break;link=&node->next;node=node->next;}return link;}
// non-original observed key-only node/header ABI views; verified generic rehash/threshold declarations retain canonical prefixes.
// 0x0000000140140430
Result_140430 Set_140430::sub_0000000140140430(const int&input){auto self=this;auto key=&input;if(!self->buckets)sub_0000000140097090_Rehash(reinterpret_cast<BlzIntHashTable*>(self),self->bucketCount);auto data=self->buckets;auto count=self->bucketCount;auto bucket=&data[Hash_140430(static_cast<long long>(*key))&(count-1)];auto link=Locate_140430(bucket,*key);auto found=*link;if(found){return Result_140430(found,bucket,data,count,false);}else{auto created=new(Allocate(sizeof(Node_140430)))Node_140430(*key);*link=created;++self->count;bool grew=sub_0000000140097CE0(reinterpret_cast<Hash_1405BBDA0*>(self));data=self->buckets;if(grew){count=self->bucketCount;bucket=&data[Hash_140430(static_cast<long long>(*key))&(count-1)];}else count=self->bucketCount;return Result_140430(created,bucket,data,count,true);}}
