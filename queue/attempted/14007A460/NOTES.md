
## 2r-lanes0406-esk (esk), 2026-12-16 21:32:43

Original-image compatibility: authenticated original88ea guarded runner; recovered and absent image ranges excluded. Reviewed full brief and canonical callees.

Twelve grounded probes. Flat manual lookup/erase360 B; mask intrinsic375 B,real std::bitset364 B, volatile word372 B rejected. Real callable/member destruction and separate Find/Erase helpers321 B; explicit observed pre-null-test bucket-count snapshot316 B. Value-based bit setters: intrinsic337 B,rotate316 B,64-bit shift316 B. Signed-ID model316 B. Original315 B keeps bucket-linkRSI and reserves unusedR14, ours swaps these causing one-byte longer prologue. Original uses register BTS for available-id update, ours shift/OR; no source for that bitset setter established. IDs appear one-based64-entry availability keys; original register BTS masks the bit index modulo64. Rotation variant in private registry-mask folder models that modulo behavior fully; ordinary shift source assumes valid allocated IDs1..64. No EQUAL claimed. Count qualifier is a labelled non-original scheduling model, not proof of original concurrency type. Actual Node destruction and canonical Head/allocator/tag release retained.
```cpp
// non-original: the volatile bucket-count snapshot preserves its observed pre-null-test header load, without claiming original synchronization semantics.
struct IAllocator_415AEB00;
struct AllocatorVtbl_14007A460 {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVtbl_14007A460* pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Action_14007A460 {virtual void Destroy(int);};
inline Action_14007A460* GetAction_14007A460(Tagged14005F1C0* p){if(p->bHeap)return (Action_14007A460*)(p->nValue&~1ull);return (Action_14007A460*)p;}
struct Head_14151F380 {unsigned long long nBuckets,nZero08,nZero10;float fLoad;long long nAvailable;};
Head_14151F380* sub_000000014007A390(); // 0x000000014007A390
struct Callable_14007A460 {Tagged14005F1C0 tag;char storage[32];~Callable_14007A460(){auto action=GetAction_14007A460(&tag);if(action){action->Destroy(0);sub_000000014005EF70(&tag);}}};
struct Node_14007A460 {Node_14007A460* next;int id;unsigned padding;Callable_14007A460 action;int nextId;};
inline unsigned long long Hash_14007A460(int id){unsigned long long h=(unsigned)id;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;h^=h>>33;return h;}
inline Node_14007A460* Find_14007A460(Head_14151F380* h,int id,Node_14007A460**& slot){auto buckets=(Node_14007A460**)h->nZero08;unsigned long long count=*(const volatile unsigned long long*)&h->nBuckets;if(!buckets)return nullptr;slot=buckets+(Hash_14007A460(id)&(count-1));auto link=slot;while(*link && (*link)->id!=id)link=&(*link)->next;return *link;}
inline void Erase_14007A460(Head_14151F380* h,Node_14007A460* found,Node_14007A460** link){auto node=*link;while(node){auto next=node->next;if(node==found){node->~Node_14007A460();auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,node);*link=next;--h->nZero10;return;}link=&node->next;node=next;}}
// Erases a chain of registered actions and returns each released id to the availability mask.
// 0x000000014007A460
void sub_000000014007A460(int id){auto h=sub_000000014007A390();for(;;){Node_14007A460** slot;auto found=Find_14007A460(h,id,slot);if(!found)break;h->nAvailable|=(long long)(1ull<<(id-1));id=found->nextId;found->nextId=0;Erase_14007A460(h,found,slot);}}

```
