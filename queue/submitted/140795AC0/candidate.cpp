#include <intrin.h>
// non-original: qualified ownership-field accesses retain the observed clear/load ordering.
struct Stack_1407915F0;
void sub_00000001407915F0(Stack_1407915F0* pStack, void* pMemory);   // 0x00000001407915F0
struct Owner_140795AC0{char unknown[0x88];};
struct Object_140795AC0{Owner_140795AC0* owner;char gap[0x18];void* volatile p20;void* volatile p28;void* volatile p30;void* volatile p38;void* volatile p40;char unknown[0x48];void* p90;char gap98[0x10];void* pA8;void* pB0;void* pB8;};
// Inferred reverse stack-allocation cleanup of the object's owned fields.
// 0x0000000140795AC0
void sub_0000000140795AC0(Object_140795AC0* self){ Object_140795AC0*& l_self = self;auto stack=(Stack_1407915F0*)((char*)l_self->owner+0x88);sub_00000001407915F0(stack,l_self->p38);sub_00000001407915F0(stack,l_self->p30);sub_00000001407915F0(stack,l_self->p28);sub_00000001407915F0(stack,l_self->p20);l_self->p40=nullptr;l_self->p38=nullptr;l_self->p30=nullptr;l_self->p28=nullptr;l_self->p20=nullptr;sub_00000001407915F0(stack,l_self->pB8);sub_00000001407915F0(stack,l_self->pB0);sub_00000001407915F0(stack,l_self->pA8);sub_00000001407915F0(stack,l_self->p90);}
