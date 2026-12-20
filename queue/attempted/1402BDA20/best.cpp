// Source-known SoundHdr loader row-vector initialization move; supplied LoadShortTxt template binds same24B helper.
// Non-original typed source adaptation of constructor move/copy semantics; no original class name claimed.
#include <vcruntime_new.h>
using U64=unsigned long long;using S64=long long;
// All312 bytes are source-known packed POD sound-row payload. No field-dependent constructor/destructor.
struct SoundRow {unsigned char payload[312];};
struct SoundVector {SoundRow*data;U64 size;S64 capacity;};
struct IAllocator_415AEB00;
struct AllocVtbl {void(*reserved)();void*(*allocate)(IAllocator_415AEB00*,U64,U64);};
struct IAllocator_415AEB00 {AllocVtbl*pVtbl;};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Initializer helper: callers supply freshly initialized/cleared destination, as actual value-return row template does.
// Owned source storage transfers; borrowed source rows copy with ordinary new-object lifetimes.
// 0x00000001402BDA20
void sub_00000001402BDA20(SoundVector*dst,SoundVector*src){
 const S64 mask=0x7FFFFFFFFFFFFFFFll;
 if(src->capacity>=0){dst->capacity&=mask;dst->data=src->data;dst->size=src->size;dst->capacity=src->capacity&mask;src->data=nullptr;src->size=0;src->capacity&=static_cast<S64>(0x8000000000000000ull);return;}
 dst->size=0;SoundRow*first=src->data;SoundRow*last=src->data+src->size;U64 count=last-first;
 if(count>static_cast<U64>(dst->capacity&mask)||dst->capacity>=0){auto a=sub_0000000140BB4BD0();auto allocate=a->pVtbl->allocate;dst->data=static_cast<SoundRow*>(allocate(a,count*sizeof(SoundRow),16));dst->capacity=count&mask;}
 SoundRow*out=dst->data;for(SoundRow*p=first;p!=last;++p,++out)new(out)SoundRow(*p);
 dst->size=count;
}
