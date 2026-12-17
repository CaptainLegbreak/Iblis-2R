#include <atomic>
#include <new>
#include <intrin.h>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Held_840450{char pad[0xE38];std::atomic<long> refs;};
struct Ref_840450{Held_840450*value;Ref_840450(const Ref_840450&source):value(source.value){if(value)value->refs.fetch_add(1,std::memory_order_relaxed);}};
struct Node_840450{Node_840450*next;unsigned int key;Ref_840450 ref;};
extern unsigned long long g_0000000141D0B5A0; // 0x0000000141D0B5A0
extern Node_840450**g_0000000141D0B5A8; // 0x0000000141D0B5A8
extern unsigned long long g_0000000141DEA298; // 0x0000000141DEA298
// Non-original observed locked hash-table/ref-count ABI prefixes.
// 0x0000000140840450
Ref_840450* sub_0000000140840450(Ref_840450*out,unsigned int key){AcquireSRWLockExclusive(&g_0000000141DEA298);if(auto buckets=g_0000000141D0B5A8){unsigned long long hash=key;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;auto slot=&buckets[hash&(g_0000000141D0B5A0-1)];auto node=*slot;while(node){if(key==node->key)break;slot=&node->next;node=*slot;}if(*slot){new(out)Ref_840450((*slot)->ref);}else out->value=nullptr;}else out->value=nullptr;ReleaseSRWLockExclusive(&g_0000000141DEA298);return out;}
