#include <intrin.h>
typedef void(*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
extern const char g_0000000141756BC0[]; // 0x0000000141756BC0
extern const char g_0000000141756B20[]; // 0x0000000141756B20
struct Ref{void**vtable;long count;};struct Shared{Ref*ptr;};
inline void Release(Ref*p){if(p&&_InterlockedExchangeAdd(&p->count,-1)==1){reinterpret_cast<void(*)(Ref*,int)>(p->vtable[0])(p,0);if(g_0000000141DE7278)g_0000000141DE7278(p,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p,0);}}
struct Owner{const void*vtable;int a,b;const void*interfaceTable;void*context;Shared first,second;int code;};
// Non-original physical incoming shared-handle cell and explicit consumed-argument release model, source ownership release is observed after construction. Explicit fallback Win64 hook adapter preserves canonical void** callee declaration.
// 0x0000000140801CA0
Owner* sub_0000000140801CA0(Owner*self,void*context,Shared*first,const Shared*second,int code){self->context=context;self->a=0;/* Non-original selected DWORD initialization preserves two observed scalar stores. */*static_cast<volatile int*>(&self->b)=0;self->vtable=g_0000000141756BC0;self->interfaceTable=g_0000000141756B20;self->first.ptr=first->ptr;if(self->first.ptr)_InterlockedIncrement(&self->first.ptr->count);self->second.ptr=second->ptr;if(self->second.ptr)_InterlockedIncrement(&self->second.ptr->count);self->code=code;Release(first->ptr);return self;}

