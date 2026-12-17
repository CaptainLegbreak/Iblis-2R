#include <intrin.h>
#include <new>
struct Allocator_140A247E0{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};struct Owner_140A247E0{char pad[16];Allocator_140A247E0*allocator;};
extern volatile long g_0000000141D0B0CC; // 0x141D0B0CC
struct Node_140A247E0{long id=_InterlockedExchangeAdd(&g_0000000141D0B0CC,1)+1;void*a=nullptr,*b=nullptr,*c=nullptr;Node_140A247E0()=default;};struct Source_140A247E0{char pad[0x40];void*a,*b,*c;};struct Variant_140A247E0{Source_140A247E0*source;int type;};struct Result_140A247E0{unsigned short status;int detail;};
// non-original: inferred node default-member construction and status-result interface.
// 0x140A247E0
Result_140A247E0*sub_0000000140A247E0(Owner_140A247E0*owner,Result_140A247E0*result,Variant_140A247E0*variant,Node_140A247E0**out){auto node=new(owner->allocator->Allocate(32,8))Node_140A247E0();switch(variant->type){case 0:case 1:case 2:{auto source=variant->source;node->a=source->a;node->b=source->b;node->c=source->c;break;}break;}*out=node;result->status=0;result->detail=0;return result;}

