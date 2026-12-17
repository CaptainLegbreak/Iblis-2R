#include <intrin.h>
// non-original: qualified ownership-field accesses retain the observed clear/load ordering.
struct Stack_1407915F0{void Pop(void*); // 0x00000001407915F0
};
struct Owner_140795AC0{char unknown[0x88];};
struct Object_140795AC0{Owner_140795AC0* owner;char gap[0x18];void* volatile p20;void* volatile p28;void* volatile p30;void* volatile p38;void* volatile p40;char unknown[0x48];void* p90;char gap98[0x10];void* pA8;void* pB0;void* pB8;};
// Inferred reverse stack-allocation cleanup of the object's owned fields.
// 0x0000000140795AC0
void sub_0000000140795AC0(Object_140795AC0* self){auto stack=(Stack_1407915F0*)((char*)self->owner+0x88);stack->Pop(self->p38);stack->Pop(self->p30);stack->Pop(self->p28);stack->Pop(self->p20);self->p40=nullptr;self->p38=nullptr;self->p30=nullptr;self->p28=nullptr;self->p20=nullptr;stack->Pop(self->pB8);stack->Pop(self->pB0);stack->Pop(self->pA8);stack->Pop(self->p90);}
