struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_1400DCC00;
void sub_00000001400DCC00(Object_1400DCC00**); // 0x00000001400DCC00
struct Node_1670A0{Node_1670A0*next;unsigned long long key;Object_1400DCC00*value;};
struct Table_1670A0{unsigned long long count;Node_1670A0**buckets;unsigned long long size;};
// Non-original eager count read qualifier retains the observed pre-guard snapshot.
// Non-original inferred pointer-identity erase after key lookup, preserving two native traversals.
// 0x0000000140138BC0
void sub_0000000140138BC0(Table_1670A0*p,unsigned long long key){auto buckets=p->buckets;auto count=*static_cast<const volatile unsigned long long*>(&p->count);if(buckets){auto hash=key;hash^=hash>>33;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;auto slot=&buckets[hash&(count-1)];auto first=*slot;auto link=slot;auto cursor=first;while(cursor){if(key==cursor->key)break;link=&cursor->next;cursor=*link;}auto found=*link;if(found){auto current=first;auto previous=slot;while(current){auto next=current->next;if(current==found){sub_00000001400DCC00(&current->value);sub_0000000140B3AC60()->Free(current);*previous=next;--p->size;break;}previous=&current->next;current=next;}}}}

