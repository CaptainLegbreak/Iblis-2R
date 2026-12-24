#include <new>
struct Allocator_140CB7840{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B0CE8[]; // 0x00000001416B0CE8
void* Object_1405FEA10(void*,void*,void*); // 0x00000001405FEA10
struct Base_140CB7840{const void* pVtbl;char unk8[0x160];Base_140CB7840(void* pFirst,void* pSecond){Object_1405FEA10(this,pFirst,pSecond);}};
struct Object_140CB7840:Base_140CB7840{const void* p168;const void* p170;const void* p178;const void* p180;int n188;Object_140CB7840(void* pFirst,void* pSecond):Base_140CB7840(pFirst,pSecond){n188=0;pVtbl=g_00000001416B0CE8;p168="BlizzardLogos";p170="LogoAnim";p178="d2intro";p180="D2x_Intro";}};
// 0x0000000140CB7840
Object_140CB7840* sub_0000000140CB7840(void* pUnused,void* pFirst,void* pSecond){void* pMemory=((Allocator_140CB7840*)((char*)&g_0000000141998D18))->Allocate(400,4);return pMemory?new(pMemory)Object_140CB7840(pFirst,pSecond):nullptr;}

