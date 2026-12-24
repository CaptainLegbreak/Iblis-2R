extern const char g_00000001416C2C50[]; // 0x00000001416C2C50
using Free_00000001405A5060=void(*)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void*,int); // 0x0000000140771F10
// iblis: differs called with hook memory/flags signature, as verified sibling1405A5060 does; fallback ignores flags.
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
struct Object_140ECC450{const void* pVtbl;char unk8[0x20-8];char lock20[0x28];void* p48;char unk50[8];void* p58;char unk60[8];void* p68;};
inline void FreePointer_140ECC450(void*& p){if(p){auto pfn=g_0000000141CF8068;if(pfn)pfn(p,0);else sub_0000000140771F10(p,0);p=nullptr;}}
// 0x0000000140ECC450
void sub_0000000140ECC450(Object_140ECC450* pThis){pThis->pVtbl=g_00000001416C2C50;FreePointer_140ECC450(pThis->p68);FreePointer_140ECC450(pThis->p58);FreePointer_140ECC450(pThis->p48);DeleteCriticalSection(pThis->lock20);}

