
## 2r-lanes0709-esk (esk), 2026-12-19 06:05:33

Source-positive game data row Move helper, independently anchored by full source-known Skills/SkillDesc241600 CompileTxt returning vector and table publication. POD primitive record types from complete Codex D2Skills/D2SkillDesc; current row extent748 (0x2EC) Skills or300 (0x12C) Desc. Initial Skills WORDS188 mistakenly meant752B: REJECT that initial extent; corrected187DWORD/748B before later probes. No parser or unknown callback body inspected. Only known engine allocator dependency.

First bitfield-capacity + placement-copy baseline468/452 or426/420; native full ownership-word write differs extra XOR/AND bitfield-publishing sequence. Explicit labelled raw capacity/highbit view + actual default initialization of newly allocated trivial Row objects before assignment restores semantic object lifetime and gives445/native452. This is valid object construction, not a fabricated deadguard or padding loop; compiler removes trivial initialization work. Ordinary per-row assignment then uses an affine combined input/output cursor, while native keeps separate cursors. Real reference construction boundary adds placement-null guard and yields465/native452 (not isolated1B in Desc); standard overlap-safe per-row memmove emits runtime calls,302B, discarded. No noexcept-contract lies, nullcheck deletion, qualifier/barrier/asm/flags/tool modifications.

Current valid raw-word/constructed-POD assignment source follows for next owner; earlier incorrect extent must never be adopted by best-score alone. No EQUAL claimed.
```cpp
// Plain engine row-vector move specialization. Complete source-identified
// Skills/SkillDesc loader241600 proves each row extent and both move call roles;
// full Codex D2Skills/D2SkillDesc records are trivial primitive metadata, no copy ctor.
// Non-original POD storage view retains every byte of the current record.
using Size=unsigned long long;
inline void*operator new(Size,void*p)noexcept{return p;}
struct Row {unsigned int data[187];};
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
inline void CopyRange(Row*first,Row*last,Row*out){for(;first!=last;++first,++out)*out=*first;}
// Moves owned storage or copies borrowed metadata into appropriate destination storage.
// 0x000000014024CC20
void sub_000000014024CC20(Array*self,Array*other){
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

```
