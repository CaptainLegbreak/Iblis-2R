#include <intrin.h>
// Non-original inferred shared-reference transfer constructor and destructor express the observed scoped ownership.
struct Shared_0000000140614050{virtual void Destroy(int);volatile long nRefs;};
struct SharedRef_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050*,Shared_0000000140614050*); // 0x000000014061D0E0
void sub_00000001407E3030(void**); // 0x00000001407E3030
using FreeHook_F5BEE0=void(*)(void*,int);
extern FreeHook_F5BEE0 g_0000000141DE7278; // 0x0000000141DE7278
struct SharedRef_0000000140614050{Shared_0000000140614050*pShared;SharedRef_0000000140614050(Shared_0000000140614050*& source):pShared(source){source=nullptr;}~SharedRef_0000000140614050(){if(pShared&&_InterlockedExchangeAdd(&pShared->nRefs,-1)==1){auto old=pShared;old->Destroy(0);auto fn=g_0000000141DE7278; if(fn)fn(old,0);else reinterpret_cast<FreeHook_F5BEE0>(sub_00000001407E3030)(old,0);}}};
// Non-original Win64 fallback ABI adapter preserves observed zero RDX while retaining canonical pointer-only declaration.
inline void Free_F5BEE0(void*p){auto fn=g_0000000141DE7278;if(fn)fn(p,0);else reinterpret_cast<FreeHook_F5BEE0>(sub_00000001407E3030)(p,0);}
struct Header_F5BEE0{unsigned int blocks,count;void sub_0000000140F5BEE0();};
// 0x0000000140F5BEE0
void Header_F5BEE0::sub_0000000140F5BEE0(){Header_F5BEE0*p=this;auto entries=(Shared_0000000140614050**)((char*)p+((unsigned long long)p->blocks+1)*16);for(unsigned int i=0;i<p->count;++i){SharedRef_0000000140614050 local(entries[i]);sub_000000014061D0E0(&local,nullptr);}Free_F5BEE0(p);}
