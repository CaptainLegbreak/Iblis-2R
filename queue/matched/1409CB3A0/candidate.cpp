#include <intrin.h>
#include <cstring>
extern volatile long g_0000000141C1DD88; // 0x0000000141C1DD88
struct Allocator_1409CB3A0{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct Result_1409CB040{short nCode;int nDetail;};
struct Node_1409CB3A0{int id;void* owner;void* allocator;void* p18;void* p20;unsigned long long capacity;unsigned long long count;void* data;float scale;unsigned padding;};
struct Factory_1409CB3A0{void* unk0;void* unk8;Allocator_1409CB3A0* allocator;Result_1409CB040 Create(void*,Node_1409CB3A0**);};
// Inferred owner-linked registry node, using sibling factory result ABI and shared id counter.
// 0x00000001409CB3A0
Result_1409CB040 Factory_1409CB3A0::Create(void*,Node_1409CB3A0** output){auto node=(Node_1409CB3A0*)allocator->Allocate(sizeof(Node_1409CB3A0),8);memset(node,0,sizeof *node);int id=_InterlockedExchangeAdd(&g_0000000141C1DD88,1)+1;node->owner=this;node->id=id;node->data=nullptr;node->count=0;node->capacity=8;node->scale=1.f;node->allocator=allocator;node->p18=nullptr;*output=node;Result_1409CB040 result;result.nCode=0;result.nDetail=0;return result;}
