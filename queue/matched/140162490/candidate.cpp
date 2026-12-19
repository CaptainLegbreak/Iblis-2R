struct Setting_00000001400A9CA0;
Setting_00000001400A9CA0*sub_00000001400A9CA0(); // 0x00000001400A9CA0
struct sub_0000000140823E40_Pipe;
void sub_0000000140823E40(sub_0000000140823E40_Pipe*); // 0x0000000140823E40
struct Node_162490{Node_162490*next;int key,value;};
struct Owner_162490{char pad0[0xE50];unsigned long long count;Node_162490**buckets;};
// Non-original observed Win64 EAX-result adaptation: canonical pipe declaration is void, actual caller uses finalstage EAX. No callee body/clobber invented.
// 0x0000000140162490
int sub_0000000140162490(Owner_162490*p,int key){if(!key)return 0;auto setting=sub_00000001400A9CA0();if(reinterpret_cast<int(*)(Setting_00000001400A9CA0*)>(sub_0000000140823E40)(setting)){if(key==64)key=128;else if(key==128)key=64;}auto buckets=p->buckets;if(!buckets)return 0;unsigned long long hash=(long long)key;hash^=hash>>33;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;auto slot=&buckets[hash&(p->count-1)];auto node=*slot;while(node){if(key==node->key)break;slot=&node->next;node=*slot;}auto found=*slot;return found?found->value:0;}
