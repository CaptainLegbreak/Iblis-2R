
## 2r-lanes0406-esk (esk), 2026-12-16 21:32:43

Original-image compatibility: authenticated original88ea guarded runner; recovered and absent image ranges excluded. Reviewed full brief and canonical callees.

Twelve grounded probes. Flat manual lookup/erase360 B; mask intrinsic375 B,real std::bitset364 B, volatile word372 B rejected. Real callable/member destruction and separate Find/Erase helpers321 B; explicit observed pre-null-test bucket-count snapshot316 B. Value-based bit setters: intrinsic337 B,rotate316 B,64-bit shift316 B. Signed-ID model316 B. Original315 B keeps bucket-linkRSI and reserves unusedR14, ours swaps these causing one-byte longer prologue. Original uses register BTS for available-id update, ours shift/OR; no source for that bitset setter established. IDs appear one-based64-entry availability keys; original register BTS masks the bit index modulo64. Rotation variant in private registry-mask folder models that modulo behavior fully; ordinary shift source assumes valid allocated IDs1..64. No EQUAL claimed. Count qualifier is a labelled non-original scheduling model, not proof of original concurrency type. Actual Node destruction and canonical Head/allocator/tag release retained.
```cpp
// non-original: the volatile bucket-count snapshot preserves its observed pre-null-test header load, without claiming original synchronization semantics.
struct IAllocator_415AEB00;
struct AllocatorVtbl_1400892B0 {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVtbl_1400892B0* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Action_1400892B0 {virtual void Destroy(int);};
inline Action_1400892B0* GetAction_1400892B0(Tagged14005F1C0* p){if(p->bHeap)return (Action_1400892B0*)(p->nValue&~1ull);return (Action_1400892B0*)p;}
struct Head_1415ADA70 {unsigned long long nBuckets,nZero08,nZero10;float fLoad;long long nAvailable;};
Head_1415ADA70* sub_00000001400891E0(); // 0x00000001400891E0
struct Callable_1400892B0 {Tagged14005F1C0 tag;char storage[32];~Callable_1400892B0(){auto action=GetAction_1400892B0(&tag);if(action){action->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Node_1400892B0 {Node_1400892B0* next;int id;unsigned padding;Callable_1400892B0 action;int nextId;};
inline unsigned long long Hash_1400892B0(int id){unsigned long long h=(unsigned)id;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;h^=h>>33;return h;}
inline Node_1400892B0* Find_1400892B0(Head_1415ADA70* h,int id,Node_1400892B0**& slot){auto buckets=(Node_1400892B0**)h->nZero08;unsigned long long count=*(const volatile unsigned long long*)&h->nBuckets;if(!buckets)return nullptr;slot=buckets+(Hash_1400892B0(id)&(count-1));auto link=slot;while(*link && (*link)->id!=id)link=&(*link)->next;return *link;}
inline void Erase_1400892B0(Head_1415ADA70* h,Node_1400892B0* found,Node_1400892B0** link){auto node=*link;while(node){auto next=node->next;if(node==found){node->~Node_1400892B0();auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,node);*link=next;--h->nZero10;return;}link=&node->next;node=next;}}
// Erases a chain of registered actions and returns each released id to the availability mask.
// 0x00000001400892B0
void sub_00000001400892B0(int id){auto h=sub_00000001400891E0();for(;;){Node_1400892B0** slot;auto found=Find_1400892B0(h,id,slot);if(!found)break;h->nAvailable|=(long long)(1ull<<(id-1));id=found->nextId;found->nextId=0;Erase_1400892B0(h,found,slot);}}

```
