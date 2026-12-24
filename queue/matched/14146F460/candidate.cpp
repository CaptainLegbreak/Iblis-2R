struct _RTL_SRWLOCK {void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Value_14146F460 {char unknown[32];unsigned long long size;};
struct Node_14146F460 {Node_14146F460* next;Value_14146F460* value;};
struct Table_14146F460 {_RTL_SRWLOCK lock;unsigned long long buckets;Node_14146F460** table;};
struct Iterator_14146F460 {Node_14146F460** bucket;Node_14146F460** end;Node_14146F460* node;Iterator_14146F460(Node_14146F460** p,unsigned long long n):bucket(p),end(p+n),node(*p){if(!node){++bucket;while(bucket<end){node=*bucket;if(node)break;++bucket;}}}void Next(){if(!node){++bucket;while(bucket<end){node=*bucket;if(node)break;++bucket;}}}};
// Non-original iterator value boundary preserves the observed initial empty-bucket check.
inline Iterator_14146F460 Begin_14146F460(Table_14146F460* p){Iterator_14146F460 it(p->table,p->buckets);return static_cast<const Iterator_14146F460&>(it);}
// Sums allocation sizes across a locked bucket-chain table.
// 0x000000014146F460
unsigned long long sub_000000014146F460(Table_14146F460* p){unsigned long long total=0;AcquireSRWLockExclusive(&p->lock);if(p->table){for(Iterator_14146F460 it=Begin_14146F460(p);it.node;it.Next()){auto value=it.node->value;/* non-original eager link snapshot preserves observed load order */ it.node=*(Node_14146F460* volatile*)&it.node->next;total+=value->size;}}ReleaseSRWLockExclusive(&p->lock);return total;}
