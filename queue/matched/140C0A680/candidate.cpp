struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node_140C0A680{Node_140C0A680* next;char unknown[16];bool active;};
struct Table_140C0A680{unsigned long long count;Node_140C0A680** buckets;};
// Inferred ClientLeaderboardService bucket teardown: destroy chains and release bucket storage.
// 0x0000000140C0A680
void sub_0000000140C0A680(Table_140C0A680* self){if(self->buckets){for(unsigned long long i=0;i<self->count;++i){auto node=self->buckets[i];while(node){auto next=node->next;node->active=false;sub_0000000140BB4BD0()->Free(node);node=next;}}auto data=self->buckets;sub_0000000140BB4BD0()->Free(data);self->buckets=nullptr;}}
