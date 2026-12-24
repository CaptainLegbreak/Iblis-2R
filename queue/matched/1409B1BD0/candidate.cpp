#include <intrin.h>
#include <new>
struct Allocator_1409B1BD0{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};struct Owner_1409B1BD0{char pad[16];Allocator_1409B1BD0*allocator;};
extern volatile long g_0000000141C1DD88; // 0x141C1DD88
struct Node_1409B1BD0{long id=_InterlockedExchangeAdd(&g_0000000141C1DD88,1)+1;void*a=nullptr,*b=nullptr,*c=nullptr;Node_1409B1BD0()=default;};struct Source_1409B1BD0{char pad[0x40];void*a,*b,*c;};struct Variant_1409B1BD0{Source_1409B1BD0*source;int type;};struct Result_1409B1BD0{unsigned short status;int detail;};
// non-original: inferred node default-member construction and status-result interface.
// 0x1409B1BD0
Result_1409B1BD0*sub_00000001409B1BD0(Owner_1409B1BD0*owner,Result_1409B1BD0*result,Variant_1409B1BD0*variant,Node_1409B1BD0**out){auto node=new(owner->allocator->Allocate(32,8))Node_1409B1BD0();switch(variant->type){case 0:case 1:case 2:{auto source=variant->source;node->a=source->a;node->b=source->b;node->c=source->c;break;}break;}*out=node;result->status=0;result->detail=0;return result;}

