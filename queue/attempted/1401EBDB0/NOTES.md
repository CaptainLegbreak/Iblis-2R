
## 2r-lanes0406-esk (esk), 2026-12-16 22:23:07

Original-image compatibility: authenticated original88ea guarded runner; recovered/missing ranges excluded. Full brief and canonical callees reviewed.

## Final bounded structural probes
Baseline manual borrowed-range copy258 B has23 register-byte differences: destination RDI versus native RSI, range-end RSI versus native RDI. Pointer/ref-result inline helper257 B with worse allocation; actual member Adopt257 B; separate CopyRange helper (zero count kept BEFORE reading source count, preserving alias behavior) returns original23 differences. Genuine std::uninitialized_copy on POD241 B (memmove); labelled non-original scalar copy constructor257 B, no exact. One generated helper had an extra brace compile error, corrected immediately. No semantic relaxation or allocator prototype guesses retained. Best baseline follows.

Original-image compatibility: guarded runner SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; excluded recovered pages not read.

```cpp
struct IAllocator_415AEB00;
struct AllocatorVtbl_1401EBDB0 {void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};
struct IAllocator_415AEB00 {AllocatorVtbl_1401EBDB0* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_1401EBDB0 {unsigned long long value;};
struct Array_1401EBDB0 {Element_1401EBDB0* data;unsigned long long count,capacity:63,notOwned:1;};
// Adopts owned storage or copies a borrowed range into suitable destination storage.
// 0x00000001401EBDB0
void sub_00000001401EBDB0(Array_1401EBDB0* p,Array_1401EBDB0* q){if(!q->notOwned){p->notOwned=0;p->data=q->data;p->count=q->count;p->capacity=q->capacity;q->data=nullptr;q->count=0;q->capacity=0;}else{p->count=0;auto first=q->data,last=first+q->count;unsigned long long count=last-first;if(count>p->capacity || !p->notOwned){auto a=sub_0000000140BB4BD0();auto allocate=a->pVtbl->Allocate;p->data=(Element_1401EBDB0*)allocate(a,count*8,16);p->capacity=count;p->notOwned=0;}auto out=p->data;for(;first!=last;++first,++out)*out=*first;p->count=count;}}

```
