struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_1382790{void*data;unsigned long long size;long long capacity;};
struct Node_1382790{Node_1382790*next;void*pad8;String_1382790 value;~Node_1382790(){if(value.capacity>=0){auto old=value.data;sub_0000000140BB4BD0()->Free(old);}}};
struct Table_1382790{unsigned long long count;Node_1382790**buckets;unsigned long long size;};
// Non-original inferred hash-chain/string cleanup prefix.
// 0x0000000141382790
void sub_0000000141382790(Table_1382790*p){if(p->buckets){for(unsigned long long i=0;i<p->count;++i){auto node=p->buckets[i];while(node){auto next=node->next;node->~Node_1382790();sub_0000000140BB4BD0()->Free(node);node=next;}p->buckets[i]=nullptr;}}p->size=0;}
