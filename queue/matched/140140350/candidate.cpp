struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node_140350{Node_140350*next;unsigned int key;};
struct Table_140350{unsigned long long count;Node_140350**buckets;unsigned long long size;};
// Non-original inferred hash-chain erase prefix; count/size live updates and ownednode release follow native.
// 0x0000000140140350
int sub_0000000140140350(Table_140350*p,const unsigned int*key){auto buckets=p->buckets;if(buckets){unsigned int value=*key;unsigned long long hash=value;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;auto slot=&buckets[hash&(p->count-1)];auto node=*slot;while(node){if(value==node->key)break;slot=&node->next;node=*slot;}auto found=*slot;if(found){auto next=found->next;sub_0000000140BB4BD0()->Free(found);*slot=next;--p->size;return 1;}}return 0;}
