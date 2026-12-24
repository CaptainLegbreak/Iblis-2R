#include <intrin.h>
typedef void(*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
extern const char g_0000000141669A98[]; // 0x0000000141669A98
extern const char g_0000000141669A40[]; // 0x0000000141669A40
struct Ref{void**vtable;long count;};struct Shared{Ref*ptr;};
inline void Release(Ref*p){if(p&&_InterlockedExchangeAdd(&p->count,-1)==1){reinterpret_cast<void(*)(Ref*,int)>(p->vtable[0])(p,0);if(g_0000000141CF8068)g_0000000141CF8068(p,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p,0);}}
struct Owner{const void*vtable;int a,b;const void*interfaceTable;void*context;Shared first,second;int code;};
// Non-original physical incoming shared-handle cell and explicit consumed-argument release model, source ownership release is observed after construction. Explicit fallback Win64 hook adapter preserves canonical void** callee declaration.
// 0x0000000140790B80
Owner* sub_0000000140790B80(Owner*self,void*context,Shared*first,const Shared*second,int code){self->context=context;self->a=0;/* Non-original selected DWORD initialization preserves two observed scalar stores. */*static_cast<volatile int*>(&self->b)=0;self->vtable=g_0000000141669A98;self->interfaceTable=g_0000000141669A40;self->first.ptr=first->ptr;if(self->first.ptr)_InterlockedIncrement(&self->first.ptr->count);self->second.ptr=second->ptr;if(self->second.ptr)_InterlockedIncrement(&self->second.ptr->count);self->code=code;Release(first->ptr);return self;}

