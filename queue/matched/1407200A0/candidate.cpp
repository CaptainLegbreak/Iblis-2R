#include <intrin.h>
// non-original: qualified ownership-field accesses retain the observed clear/load ordering.
struct Stack_14071E4D0;
void sub_000000014071E4D0(Stack_14071E4D0* pStack, void* pMemory);   // 0x000000014071E4D0
struct Owner_1407200A0{char unknown[0x88];};
struct Object_1407200A0{Owner_1407200A0* owner;char gap[0x18];void* volatile p20;void* volatile p28;void* volatile p30;void* volatile p38;void* volatile p40;char unknown[0x48];void* p90;char gap98[0x10];void* pA8;void* pB0;void* pB8;};
// Inferred reverse stack-allocation cleanup of the object's owned fields.
// 0x00000001407200A0
void sub_00000001407200A0(Object_1407200A0* self){ Object_1407200A0*& l_self = self;auto stack=(Stack_14071E4D0*)((char*)l_self->owner+0x88);sub_000000014071E4D0(stack,l_self->p38);sub_000000014071E4D0(stack,l_self->p30);sub_000000014071E4D0(stack,l_self->p28);sub_000000014071E4D0(stack,l_self->p20);l_self->p40=nullptr;l_self->p38=nullptr;l_self->p30=nullptr;l_self->p28=nullptr;l_self->p20=nullptr;sub_000000014071E4D0(stack,l_self->pB8);sub_000000014071E4D0(stack,l_self->pB0);sub_000000014071E4D0(stack,l_self->pA8);sub_000000014071E4D0(stack,l_self->p90);}
