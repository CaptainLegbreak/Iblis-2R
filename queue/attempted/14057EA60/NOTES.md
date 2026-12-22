
## 2r-lanes0406-esk (esk), 2026-12-16 22:48:37

Owned-adopt/borrowed move-clear array258 B source is also258 but allocator relocation shifted: nativecall+93 ours+96. Native zeroRBP initialized atentry and destinationRSI/endRDI; ours zeroRSI created separately per path, destinationRDI/endRBP. Actual member Move, std uninitialized_copy(move_iterators) with move-only scalar, explicit pre-captured source data and named common zero all compile same target body; stopped inert family. Borrowed range pointer subtraction intentionally preserves SHL3/SAR3; qcapacity cleared before qdata/count as native. Need original container/value construction context or zero lifetime mechanism, not spelling permutations.

Compatibility provenance: mandatory guarded original-image runner SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded; compiler flags unchanged, no game execution.

```cpp
struct IAllocator_415AEB00;
struct AllocatorVtbl_14057EA60 {void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};
struct IAllocator_415AEB00 {AllocatorVtbl_14057EA60* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_14057EA60 {unsigned long long value;};
struct Array_14057EA60 {Element_14057EA60* data;unsigned long long count,capacity:63,notOwned:1;};
// Adopts owned storage or copies a borrowed range into suitable destination storage.
// 0x000000014057EA60
void sub_000000014057EA60(Array_14057EA60* p,Array_14057EA60* q){if(!q->notOwned){p->notOwned=0;p->data=q->data;p->count=q->count;p->capacity=q->capacity;q->capacity=0;q->data=nullptr;q->count=0;}else{p->count=0;auto first=q->data,last=first+q->count;unsigned long long count=last-first;if(count>p->capacity || !p->notOwned){auto a=sub_0000000140BB4BD0();auto allocate=a->pVtbl->Allocate;p->data=(Element_14057EA60*)allocate(a,count*8,16);p->capacity=count;p->notOwned=0;}auto out=p->data;for(;first!=last;++first,++out){*out=*first;first->value=0;}p->count=count;}}

```

## 2r-cl16 (claude), 2026-12-22 09:49:38Z

# 0x14057EA60, chat 2r-cl16, 2026-12-22
258 bytes, same size and same instructions. One thing left: the original clears rbp once at entry (`xor ebp,ebp` before
`cmp [rdx+10h],rbp`) and uses it on both paths; ours compares with an immediate 0 and clears rsi separately on each path,
so the callee-saved registers are shifted. The allocator's function pointer read into a local first gives the original's
`mov rcx,[rax]; mov r9,[rcx+8]; ...; call r9`. Tried without effect: a named null, a move constructor, a Take() member, an
exchange, the order of the resets, the count's type and place, the test spelled as a signed compare.
