#include <intrin.h>
#include <cstring>
extern volatile long g_0000000141D0B0CC; // 0x0000000141D0B0CC
struct Allocator_140A3E090{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct Result_140A3DD30{short nCode;int nDetail;};
struct Node_140A3E090{int id;void* owner;void* allocator;void* p18;void* p20;unsigned long long capacity;unsigned long long count;void* data;float scale;unsigned padding;};
struct Factory_140A3E090{void* unk0;void* unk8;Allocator_140A3E090* allocator;Result_140A3DD30 Create(void*,Node_140A3E090**);};
// Inferred owner-linked registry node, using sibling factory result ABI and shared id counter.
// 0x0000000140A3E090
Result_140A3DD30 Factory_140A3E090::Create(void*,Node_140A3E090** output){auto node=(Node_140A3E090*)allocator->Allocate(sizeof(Node_140A3E090),8);memset(node,0,sizeof *node);int id=_InterlockedExchangeAdd(&g_0000000141D0B0CC,1)+1;node->owner=this;node->id=id;node->data=nullptr;node->count=0;node->capacity=8;node->scale=1.f;node->allocator=allocator;node->p18=nullptr;*output=node;Result_140A3DD30 result;result.nCode=0;result.nDetail=0;return result;}
