#include <intrin.h>
struct Rep_140C9FA00{void* vtable;volatile long uses;};
inline bool Acquire_140C9FA00(Rep_140C9FA00* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C9FA00{void* object;Rep_140C9FA00* rep;};
struct Record_140C9FA00{Ref_140C9FA00 first;void* moveA;void* moveB;Ref_140C9FA00 second;int a,b,c,d;};
inline void CopyRef_140C9FA00(Ref_140C9FA00* dest,const Ref_140C9FA00* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C9FA00(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
// 0x0000000140C9FA00
Record_140C9FA00* sub_0000000140C9FA00(Record_140C9FA00* self,Record_140C9FA00* source){CopyRef_140C9FA00(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C9FA00(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}
