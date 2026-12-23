#include <intrin.h>
struct Rep_140C9FA00{void* vtable;volatile long uses;};
inline bool Acquire_140C9FA00(Rep_140C9FA00* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C9FA00{void* object;Rep_140C9FA00* rep;};
struct Record_140C9FA00{Ref_140C9FA00 first;void* moveA;void* moveB;Ref_140C9FA00 second;int a,b,c,d;};
inline void CopyRef_140C9FA00(Ref_140C9FA00* dest,const Ref_140C9FA00* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C9FA00(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140C9FA00
__declspec(noinline) Record_140C9FA00* sub_0000000140C9FA00(Record_140C9FA00* self,Record_140C9FA00* source){CopyRef_140C9FA00(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C9FA00(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}
}

extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_00000001417936D0[];   // 0x00000001417936D0

struct Payload_140CA00B0
{
    Record_140C9FA00 tRecord;               // 0x00
    void* pMoveA;                           // 0x40
    void* pMoveB;                           // 0x48
};

struct Holder_140CA00B0
{
    const void* pVtbl;                      // 0x00
    Payload_140CA00B0 tPayload;             // 0x08
};

// Move-constructs a copy of this holder into the given memory: the base table first, the record copied, the two
// owned pointers taken over, then the holder's own table. Returns the new holder.
// 0x0000000140CA00B0
Holder_140CA00B0* sub_0000000140CA00B0(Holder_140CA00B0* pThis, Holder_140CA00B0* pMemory)
{
    pMemory->pVtbl = (char*)g_0000000141717B20;
    Payload_140CA00B0* pSource = &pThis->tPayload;
    Payload_140CA00B0* pTarget = &pMemory->tPayload;
    sub_0000000140C9FA00(&pTarget->tRecord, &pSource->tRecord);
    pTarget->pMoveA = pSource->pMoveA;
    pTarget->pMoveB = pSource->pMoveB;
    pSource->pMoveA = nullptr;
    pSource->pMoveB = nullptr;
    pMemory->pVtbl = g_00000001417936D0;
    return pMemory;
}
