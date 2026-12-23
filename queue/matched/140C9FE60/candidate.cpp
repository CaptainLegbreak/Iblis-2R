#include <new>
#include <intrin.h>
struct Rep_140C9FA00{void* vtable;volatile long uses;};
inline bool Acquire_140C9FA00(Rep_140C9FA00* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C9FA00{void* object;Rep_140C9FA00* rep;};
struct Record_140C9FA00{Ref_140C9FA00 first;void* moveA;void* moveB;Ref_140C9FA00 second;int a,b,c,d;};
inline void CopyRef_140C9FA00(Ref_140C9FA00* dest,const Ref_140C9FA00* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C9FA00(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
// 0x0000000140C9FA00
static __declspec(noinline) Record_140C9FA00* sub_0000000140C9FA00(Record_140C9FA00* self,Record_140C9FA00* source){CopyRef_140C9FA00(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C9FA00(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}

struct String_00000001402A5050
{
    void* aData[2];

    String_00000001402A5050(const String_00000001402A5050& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417936A0[];   // 0x00000001417936A0

struct Bound_140C9FE60
{
    String_00000001402A5050 tFirst;               // 0x00
    char unk0x10[0xB8 - 0x10];
    Record_140C9FA00 tSecond;              // 0xB8
};
struct Event140C9FE60
{
    void** pVTable;                         // 0x00
    Bound_140C9FE60 tBound;                 // 0x08
};

__forceinline void CopyBound_140C9FE60(Bound_140C9FE60* pTo, const Bound_140C9FE60* pFrom)
{
    new (&pTo->tFirst) String_00000001402A5050(pFrom->tFirst);
    sub_0000000140C9FA00(&pTo->tSecond, const_cast<Record_140C9FA00*>(&pFrom->tSecond));
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C9FE60
Event140C9FE60* sub_0000000140C9FE60(const Event140C9FE60* pThis, Event140C9FE60* pWhere)
{
    const Bound_140C9FE60* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C9FE60(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417936A0;
    return pWhere;
}
