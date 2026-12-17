struct Result14130BC50{void* pNode;void* pUnk8;bool bInserted;};
Result14130BC50* sub_0000000141313A70(void*,Result14130BC50*,void**); // 0x0000000141313A70
struct Node{Node* next;void* key;};struct Owner{char prefix[0x90];unsigned long long count;Node** buckets;char gapA0[0x10];};
inline unsigned long long Hash(unsigned long long x){x^=x>>33;x*=0xff51afd7ed558ccdull;x^=x>>33;x*=0xc4ceb9fe1a85ec53ull;x^=x>>33;return x;}
// 0x0000000141336CA0
void sub_0000000141336CA0(Owner* self,void* key){if(self->buckets){auto link=&self->buckets[Hash(reinterpret_cast<unsigned long long>(key))&(self->count-1)];auto node=*link;while(node){if(key==node->key)break;link=&node->next;node=node->next;}if(*link){Result14130BC50 result;sub_0000000141313A70(reinterpret_cast<char*>(self)+0xB0,&result,&key);}}}
