// Plain engine row-vector move specialization. Complete source-identified
// Skills/SkillDesc loader241600 proves each row extent and both move call roles;
// full Codex D2Skills/D2SkillDesc records are trivial primitive metadata, no copy ctor.
// Non-original POD storage view retains every byte of the current record.
using Size=unsigned long long;
inline void*operator new(Size,void*p)noexcept{return p;}
struct Row {unsigned int data[75];};
struct IAllocator_415AEB00;
struct AllocatorVTable {void*slot0;void*(*Allocate)(IAllocator_415AEB00*,Size,Size);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable*pVtbl;};
IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0
// iblis: differs explicit physical vtable matches proven engine allocation ABI.
struct Array {Row*data;Size size,capacity;};
// Non-original explicit packed ownership-word view, same63-bit capacity/high ownership bit.
// Start trivial metadata object lifetimes in newly allocated storage before POD assignment;
// default initialization leaves payload unspecified until CopyRange writes every byte.
inline Row*AllocateRows(Size count){auto a=FOG_GetAllocator();auto allocate=a->pVtbl->Allocate;auto data=(Row*)allocate(a,count*sizeof(Row),16);for(Size i=0;i<count;++i)new(data+i)Row;return data;}
// Non-original explicit reference construction boundary, as standard uninitialized-copy helpers use.
inline void ConstructRow(Row&out,const Row&source){new(&out)Row(source);}
inline void CopyRange(Row*first,Row*last,Row*out){for(;first!=last;++first,++out)ConstructRow(*out,*first);}
// Moves owned storage or copies borrowed metadata into appropriate destination storage.
// 0x000000014024CEE0
void sub_000000014024CEE0(Array*self,Array*other){
 const Size mask=0x7FFFFFFFFFFFFFFFULL;
 if(static_cast<long long>(other->capacity)>=0){
  auto data=other->data;
  self->capacity&=mask;
  self->data=data;self->size=other->size;self->capacity=other->capacity&mask;
  other->data=nullptr;other->size=0;other->capacity&=~mask;
 }else{
  self->size=0;
  auto first=other->data;auto last=first+other->size;Size count=last-first;
  if(count>(self->capacity&mask)||static_cast<long long>(self->capacity)>=0){self->data=AllocateRows(count);self->capacity=count&mask;}
  CopyRange(first,last,self->data);self->size=count;
 }
}
