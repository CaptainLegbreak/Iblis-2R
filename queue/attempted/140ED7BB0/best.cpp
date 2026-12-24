#include <intrin.h>
// Non-original inferred shared-reference transfer constructor and destructor express the observed scoped ownership.
struct Shared_00000001405A5060{virtual void Destroy(int);volatile long nRefs;};
struct SharedRef_00000001405A5060;
void sub_00000001405AD780(SharedRef_00000001405A5060*,Shared_00000001405A5060*); // 0x00000001405AD780
void sub_0000000140771F10(void**); // 0x0000000140771F10
using FreeHook_F5BEE0=void(*)(void*,int);
extern FreeHook_F5BEE0 g_0000000141CF8068; // 0x0000000141CF8068
struct SharedRef_00000001405A5060{Shared_00000001405A5060*pShared;SharedRef_00000001405A5060(Shared_00000001405A5060*& source):pShared(source){source=nullptr;}~SharedRef_00000001405A5060(){if(pShared&&_InterlockedExchangeAdd(&pShared->nRefs,-1)==1){auto old=pShared;old->Destroy(0);auto fn=g_0000000141CF8068; if(fn)fn(old,0);else reinterpret_cast<FreeHook_F5BEE0>(sub_0000000140771F10)(old,0);}}};
// Non-original Win64 fallback ABI adapter preserves observed zero RDX while retaining canonical pointer-only declaration.
inline void Free_F5BEE0(void*p){auto fn=g_0000000141CF8068;if(fn)fn(p,0);else reinterpret_cast<FreeHook_F5BEE0>(sub_0000000140771F10)(p,0);}
struct Header_F5BEE0{unsigned int blocks,count;void sub_0000000140ED7BB0();};
// 0x0000000140ED7BB0
void Header_F5BEE0::sub_0000000140ED7BB0(){Header_F5BEE0*p=this;auto entries=(Shared_00000001405A5060**)((char*)p+((unsigned long long)p->blocks+1)*16);for(unsigned int i=0;i<p->count;++i){SharedRef_00000001405A5060 local(entries[i]);sub_00000001405AD780(&local,nullptr);}Free_F5BEE0(p);}
