#include <xmmintrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
class IAllocator_140BC5E50;
char* sub_0000000140BC5E50(const char*,IAllocator_140BC5E50*); // 0x0000000140BC5E50
struct Value_14081C560 {union {void* pointer;unsigned scalar;unsigned long long words[2];} payload;union{unsigned long long tag;struct{unsigned kind,padding;};};};
// Non-original allocator prefix cast reconciles canonical full allocator and the verified strdup helper interface.
// Non-original explicit SIMD payload copy models the observed16-byte variant value.
// Assigns scalar, inline and owned-string representations with allocator-aware copying.
// 0x000000014081C560
Value_14081C560* sub_000000014081C560(Value_14081C560* p,const Value_14081C560* q){if(p==q)return p;if(p->kind==3&&p->payload.pointer)sub_0000000140BB4BD0()->Free(p->payload.pointer);_mm_storeu_ps((float*)&p->payload,_mm_setzero_ps());p->kind=0;p->padding=0;auto kind=q->kind;if(kind==1){if(q->payload.scalar){p->payload.scalar=q->payload.scalar;p->kind=1;}return p;}if(kind==2){p->kind=kind;_mm_storeu_ps((float*)&p->payload,_mm_loadu_ps((const float*)&q->payload));return p;}if(kind==3&&q->payload.pointer){auto text=(const char*)q->payload.pointer;p->kind=kind;p->payload.pointer=sub_0000000140BC5E50(text,reinterpret_cast<IAllocator_140BC5E50*>(sub_0000000140BB4BD0()));}return p;}
