// Ported by tools/clone_port.py from the verified 0x00000001402E7B40 (sub_00000001402E7B40): the same code once relocations are masked.
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node {Node* next;unsigned key;};
extern unsigned long long g_00000001418FC798; // 0x00000001418FC798
extern Node** g_00000001418FC7A0; // 0x00000001418FC7A0
extern unsigned long long g_00000001418FC7A8; // 0x00000001418FC7A8
inline unsigned long long Hash(unsigned key){unsigned long long h=key;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
// 0x000000014015C310
void sub_000000014015C310(unsigned key){auto buckets=g_00000001418FC7A0;if(!buckets)return;auto bucket=&buckets[Hash(key)&(g_00000001418FC798-1)];auto head=*bucket;auto slot=bucket;for(auto current=head;current;current=current->next){if(key==current->key)break;slot=&current->next;}auto found=*slot;if(found&&head){auto previous=bucket;for(auto node=head;node;){auto next=node->next;if(node==found){sub_0000000140B3AC60()->Free(node);*previous=next;--g_00000001418FC7A8;break;}previous=&node->next;node=next;}}}

