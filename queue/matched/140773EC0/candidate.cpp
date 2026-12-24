#include <intrin.h>
struct Body{virtual void Destroy(int);volatile long refs;unsigned unknown;int flags;char gap[0xC];union{char local[1];char* external;};const char* Data()const{return flags<0?external:local;}};
struct Ref{Body* p;~Ref();};
typedef void (*Free_00000001405A5060)(void*,int);
static Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
void sub_00000001405AD780(Ref*,Body*); // 0x00000001405AD780
// iblis: differs inferred local-prefix layout names; physical pointer fields and refcount semantics agree with canonical SharedRef.
Ref* sub_0000000140773860(Ref*,const char*,int); // 0x0000000140773860
// iblis: differs explicit observed Win64 output-pointer return model: native consumes RAX as initialized output Ref pointer; canonical void declaration omits this observed result.
inline Ref::~Ref(){Body* body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141CF8068)g_0000000141CF8068(body,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(body,0);}}
// non-original: physical returned-output model and ABI-compatible free-hook fallback cast; compiler read phase retains native owner reload before length.
// 0x0000000140773EC0
void sub_0000000140773EC0(Ref* self){Body* body=self->p;if(!body)return;auto data=body->Data();if(!data||static_cast<unsigned>(body->refs)<=1)return;_ReadWriteBarrier();Ref temporary;auto result=sub_0000000140773860(&temporary,data,self->p->flags&0x3fffffff);auto old=self->p;self->p=result->p;result->p=old;sub_00000001405AD780(result,nullptr);}


