struct Setting_00000001400990D0;
Setting_00000001400990D0*sub_00000001400990D0(); // 0x00000001400990D0
struct sub_00000001407B2D20_Pipe;
void sub_00000001407B2D20(sub_00000001407B2D20_Pipe*); // 0x00000001407B2D20
struct Node_162490{Node_162490*next;int key,value;};
struct Owner_162490{char pad0[0xE50];unsigned long long count;Node_162490**buckets;};
// Non-original observed Win64 EAX-result adaptation: canonical pipe declaration is void, actual caller uses finalstage EAX. No callee body/clobber invented.
// 0x0000000140136200
int sub_0000000140136200(Owner_162490*p,int key){if(!key)return 0;auto setting=sub_00000001400990D0();if(reinterpret_cast<int(*)(Setting_00000001400990D0*)>(sub_00000001407B2D20)(setting)){if(key==64)key=128;else if(key==128)key=64;}auto buckets=p->buckets;if(!buckets)return 0;unsigned long long hash=(long long)key;hash^=hash>>33;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;auto slot=&buckets[hash&(p->count-1)];auto node=*slot;while(node){if(key==node->key)break;slot=&node->next;node=*slot;}auto found=*slot;return found?found->value:0;}
