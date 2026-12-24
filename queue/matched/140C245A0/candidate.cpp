#include <intrin.h>
struct Rep_140C23F30{void* vtable;volatile long uses;};
inline bool Acquire_140C23F30(Rep_140C23F30* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C23F30{void* object;Rep_140C23F30* rep;};
struct Record_140C23F30{Ref_140C23F30 first;void* moveA;void* moveB;Ref_140C23F30 second;int a,b,c,d;};
inline void CopyRef_140C23F30(Ref_140C23F30* dest,const Ref_140C23F30* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C23F30(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140C23F30
__declspec(noinline) Record_140C23F30* sub_0000000140C23F30(Record_140C23F30* self,Record_140C23F30* source){CopyRef_140C23F30(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C23F30(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}
}

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_00000001416A60D8[];   // 0x00000001416A60D8

struct Payload_140C245A0
{
    Record_140C23F30 tRecord;               // 0x00
    void* pMoveA;                           // 0x40
    void* pMoveB;                           // 0x48
};

struct Holder_140C245A0
{
    const void* pVtbl;                      // 0x00
    Payload_140C245A0 tPayload;             // 0x08
};

// Move-constructs a copy of this holder into the given memory: the base table first, the record copied, the two
// owned pointers taken over, then the holder's own table. Returns the new holder.
// 0x0000000140C245A0
Holder_140C245A0* sub_0000000140C245A0(Holder_140C245A0* pThis, Holder_140C245A0* pMemory)
{
    pMemory->pVtbl = (char*)g_000000014162BCF0;
    Payload_140C245A0* pSource = &pThis->tPayload;
    Payload_140C245A0* pTarget = &pMemory->tPayload;
    sub_0000000140C23F30(&pTarget->tRecord, &pSource->tRecord);
    pTarget->pMoveA = pSource->pMoveA;
    pTarget->pMoveB = pSource->pMoveB;
    pSource->pMoveA = nullptr;
    pSource->pMoveB = nullptr;
    pMemory->pVtbl = g_00000001416A60D8;
    return pMemory;
}
