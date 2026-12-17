// non-original: volatile count snapshot preserves observed header read order; original synchronization type unknown.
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
