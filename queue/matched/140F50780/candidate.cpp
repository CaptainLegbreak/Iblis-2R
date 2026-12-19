extern const char g_00000001417B0250[]; // 0x00000001417B0250
using Free_0000000140614050=void(*)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void*,int); // 0x00000001407E3030
// iblis: differs called with hook memory/flags signature, as verified sibling140614050 does; fallback ignores flags.
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
struct Object_140F50780{const void* pVtbl;char unk8[0x20-8];char lock20[0x28];void* p48;char unk50[8];void* p58;char unk60[8];void* p68;};
inline void FreePointer_140F50780(void*& p){if(p){auto pfn=g_0000000141DE7278;if(pfn)pfn(p,0);else sub_00000001407E3030(p,0);p=nullptr;}}
// 0x0000000140F50780
void sub_0000000140F50780(Object_140F50780* pThis){pThis->pVtbl=g_00000001417B0250;FreePointer_140F50780(pThis->p68);FreePointer_140F50780(pThis->p58);FreePointer_140F50780(pThis->p48);DeleteCriticalSection(pThis->lock20);}

