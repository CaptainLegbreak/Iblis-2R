#include <new>
struct BlzIntHashNode{BlzIntHashNode* pNext;int nKey,nValue;};
struct BlzIntHashTable{unsigned long long nBucketCount;BlzIntHashNode** ppBuckets;unsigned long long nSize;float fMaxLoadFactor;};
void sub_0000000140097090_Rehash(BlzIntHashTable*,unsigned long long); // 0x140097090
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_1405BBDA0 declaration is same prefix viewed by grow helper.
bool sub_0000000140097CE0(BlzIntHashTable*); // 0x140097CE0
// iblis: differs Same table prefix as canonical Hash_1405BBDA0 view; actual rehash template uses BlzIntHashTable.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x140BB4BD0
struct VTable{void* unused;void*(*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};
inline unsigned long long Hash(const int& key){unsigned long long x=static_cast<long long>(key);x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
// non-original: reconstructed node-link lookup boundary, with value-captured comparison key.
inline BlzIntHashNode** FindLink(BlzIntHashNode** link,int key){auto node=*link;while(node){if(key==node->nKey)break;link=&node->pNext;node=*link;}return link;}
// non-original: reconstructed node-return boundary underlying value lookup; actual helper identity unknown.
inline BlzIntHashNode* GetNode(BlzIntHashTable* map,const int* key){if(!map->ppBuckets)sub_0000000140097090_Rehash(map,map->nBucketCount);auto bucket=&map->ppBuckets[Hash(*key)&(map->nBucketCount-1)];auto link=FindLink(bucket,*key);if(!*link){auto allocator=sub_0000000140BB4BD0();auto allocate=(*reinterpret_cast<VTable**>(allocator))->Allocate;auto node=static_cast<BlzIntHashNode*>(allocate(allocator,16,16));node->pNext=*bucket;node->nKey=*key;node->nValue=0;*bucket=node;++map->nSize;sub_0000000140097CE0(map);return node;}return *link;}
// 0x1402255D0
int* sub_00000001402255D0(BlzIntHashTable* map,const int* key){return &GetNode(map,key)->nValue;}
