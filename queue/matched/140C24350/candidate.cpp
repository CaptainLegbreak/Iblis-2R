#include <new>
#include <intrin.h>
struct Rep_140C23F30{void* vtable;volatile long uses;};
inline bool Acquire_140C23F30(Rep_140C23F30* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C23F30{void* object;Rep_140C23F30* rep;};
struct Record_140C23F30{Ref_140C23F30 first;void* moveA;void* moveB;Ref_140C23F30 second;int a,b,c,d;};
inline void CopyRef_140C23F30(Ref_140C23F30* dest,const Ref_140C23F30* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C23F30(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
// 0x0000000140C23F30
static __declspec(noinline) Record_140C23F30* sub_0000000140C23F30(Record_140C23F30* self,Record_140C23F30* source){CopyRef_140C23F30(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C23F30(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}

struct String_000000014025D300
{
    void* aData[2];

    String_000000014025D300(const String_000000014025D300& other);   // 0x000000014025D300
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A6118[];   // 0x00000001416A6118

struct Bound_140C24350
{
    String_000000014025D300 tFirst;               // 0x00
    char unk0x10[0xB8 - 0x10];
    Record_140C23F30 tSecond;              // 0xB8
};
struct Event140C24350
{
    void** pVTable;                         // 0x00
    Bound_140C24350 tBound;                 // 0x08
};

__forceinline void CopyBound_140C24350(Bound_140C24350* pTo, const Bound_140C24350* pFrom)
{
    new (&pTo->tFirst) String_000000014025D300(pFrom->tFirst);
    sub_0000000140C23F30(&pTo->tSecond, const_cast<Record_140C23F30*>(&pFrom->tSecond));
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C24350
Event140C24350* sub_0000000140C24350(const Event140C24350* pThis, Event140C24350* pWhere)
{
    const Bound_140C24350* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140C24350(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A6118;
    return pWhere;
}
