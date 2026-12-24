#include <intrin.h>
struct Rep_140C23F30{void* vtable;volatile long uses;};
inline bool Acquire_140C23F30(Rep_140C23F30* rep){long count=rep->uses;while(count){long old=_InterlockedCompareExchange(&rep->uses,(long)((unsigned long)count+1),count);if(old==count)return true;count=old;}return false;}
struct Ref_140C23F30{void* object;Rep_140C23F30* rep;};
struct Record_140C23F30{Ref_140C23F30 first;void* moveA;void* moveB;Ref_140C23F30 second;int a,b,c,d;};
inline void CopyRef_140C23F30(Ref_140C23F30* dest,const Ref_140C23F30* source){dest->object=source->object;auto rep=source->rep;dest->rep=rep;if(rep&&!Acquire_140C23F30(rep))dest->object=nullptr;}
// Inferred conditional reference acquisition plus ownership-pair transfer; failed acquisition clears object only, as observed.
// 0x0000000140C23F30
Record_140C23F30* sub_0000000140C23F30(Record_140C23F30* self,Record_140C23F30* source){CopyRef_140C23F30(&self->first,&source->first);self->moveA=source->moveA;self->moveB=source->moveB;source->moveA=nullptr;source->moveB=nullptr;CopyRef_140C23F30(&self->second,&source->second);self->a=source->a;self->b=source->b;self->c=source->c;self->d=source->d;return self;}
