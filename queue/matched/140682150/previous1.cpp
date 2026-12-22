#include <new>
struct Allocator_140682150{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
extern const char g_0000000141740048[]; // 0x0000000141740048
void* sub_000000014066E350(void*,void*,void*); // 0x000000014066E350
struct Base_140682150{const void* pVtbl;char unk8[0x160];Base_140682150(void* pFirst,void* pSecond){sub_000000014066E350(this,pFirst,pSecond);}};
struct Object_140682150:Base_140682150{int nType;unsigned long long n170,n178,n180,n188;Object_140682150(void* pFirst,void* pSecond):Base_140682150(pFirst,pSecond){nType=125;pVtbl=g_0000000141740048;n170=0;n178=0;n180=0;n188=0;}};
// 0x0000000140682150
Object_140682150* sub_0000000140682150(void* pUnused,void* pFirst,void* pSecond){void* pMemory=((Allocator_140682150*)g_0000000141A87F18)->Allocate(400,4);return pMemory?new(pMemory)Object_140682150(pFirst,pSecond):nullptr;}

