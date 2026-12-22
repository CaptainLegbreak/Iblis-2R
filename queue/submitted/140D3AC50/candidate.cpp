#include <new>
struct Allocator_140D3AC50{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
extern const char g_000000014179E2A0[]; // 0x000000014179E2A0
extern const char g_000000014179E240[]; // 0x000000014179E240
extern const char g_000000014179E250[]; // 0x000000014179E250
extern const char g_000000014171CA70[]; // 0x000000014171CA70
extern const char g_000000014179E260[]; // 0x000000014179E260
void* sub_000000014066E350(void*,void*,void*); // 0x000000014066E350
struct Base_140D3AC50{const void* pVtbl;char unk8[0x160];Base_140D3AC50(void* pFirst,void* pSecond){sub_000000014066E350(this,pFirst,pSecond);}};
struct Object_140D3AC50:Base_140D3AC50{const void* p168;const void* p170;const void* p178;const void* p180;int n188;Object_140D3AC50(void* pFirst,void* pSecond):Base_140D3AC50(pFirst,pSecond){n188=0;pVtbl=g_000000014179E2A0;p168=g_000000014179E240;p170=g_000000014179E250;p178=g_000000014171CA70;p180=g_000000014179E260;}};
// 0x0000000140D3AC50
Object_140D3AC50* sub_0000000140D3AC50(void* pUnused,void* pFirst,void* pSecond){void* pMemory=((Allocator_140D3AC50*)g_0000000141A87F18)->Allocate(400,4);return pMemory?new(pMemory)Object_140D3AC50(pFirst,pSecond):nullptr;}

