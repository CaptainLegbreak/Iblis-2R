struct _RTL_SRWLOCK {void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Value_1414FDA90 {char unknown[32];unsigned long long size;};
struct Node_1414FDA90 {Node_1414FDA90* next;Value_1414FDA90* value;};
struct Table_1414FDA90 {_RTL_SRWLOCK lock;unsigned long long buckets;Node_1414FDA90** table;};
struct Iterator_1414FDA90 {Node_1414FDA90** bucket;Node_1414FDA90** end;Node_1414FDA90* node;Iterator_1414FDA90(Node_1414FDA90** p,unsigned long long n):bucket(p),end(p+n),node(*p){if(!node){++bucket;while(bucket<end){node=*bucket;if(node)break;++bucket;}}}void Next(){if(!node){++bucket;while(bucket<end){node=*bucket;if(node)break;++bucket;}}}};
// Non-original iterator value boundary preserves the observed initial empty-bucket check.
inline Iterator_1414FDA90 Begin_1414FDA90(Table_1414FDA90* p){Iterator_1414FDA90 it(p->table,p->buckets);return static_cast<const Iterator_1414FDA90&>(it);}
// Sums allocation sizes across a locked bucket-chain table.
// 0x00000001414FDA90
unsigned long long sub_00000001414FDA90(Table_1414FDA90* p){unsigned long long total=0;AcquireSRWLockExclusive(&p->lock);if(p->table){for(Iterator_1414FDA90 it=Begin_1414FDA90(p);it.node;it.Next()){auto value=it.node->value;/* non-original eager link snapshot preserves observed load order */ it.node=*(Node_1414FDA90* volatile*)&it.node->next;total+=value->size;}}ReleaseSRWLockExclusive(&p->lock);return total;}
