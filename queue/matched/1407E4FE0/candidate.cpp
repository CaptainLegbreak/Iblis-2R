#include <intrin.h>
struct Body{virtual void Destroy(int);volatile long refs;unsigned unknown;int flags;char gap[0xC];union{char local[1];char* external;};const char* Data()const{return flags<0?external:local;}};
struct Ref{Body* p;~Ref();};
typedef void (*Free_0000000140614050)(void*,int);
static Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
void sub_000000014061D0E0(Ref*,Body*); // 0x000000014061D0E0
// iblis: differs inferred local-prefix layout names; physical pointer fields and refcount semantics agree with canonical SharedRef.
Ref* sub_00000001407E4980(Ref*,const char*,int); // 0x00000001407E4980
// iblis: differs explicit observed Win64 output-pointer return model: native consumes RAX as initialized output Ref pointer; canonical void declaration omits this observed result.
inline Ref::~Ref(){Body* body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(body,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(body,0);}}
// non-original: physical returned-output model and ABI-compatible free-hook fallback cast; compiler read phase retains native owner reload before length.
// 0x00000001407E4FE0
void sub_00000001407E4FE0(Ref* self){Body* body=self->p;if(!body)return;auto data=body->Data();if(!data||static_cast<unsigned>(body->refs)<=1)return;_ReadWriteBarrier();Ref temporary;auto result=sub_00000001407E4980(&temporary,data,self->p->flags&0x3fffffff);auto old=self->p;self->p=result->p;result->p=old;sub_000000014061D0E0(result,nullptr);}


