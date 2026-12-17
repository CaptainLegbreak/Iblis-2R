
## 2r-lanes0406-esk (esk), 2026-12-16 21:11:37

Original-image compatibility: authenticated original88ea guarded runner; recovered/absent ranges excluded. Canonical declarations/layout prefixes copied from verified sources.

9 grounded probes. Flat growth307 B vs306 B. Real inline GrowBy helper restores306 B and target preserved-register assignments, but114 different scratch/scheduling bytes; body best in best.cpp. Target raw-capacityR10/maskedR8/requiredR9, ours rawR9/maskedRDX/requiredR8. Actual direct bitfield half read in helper restores raw-shift/mask3fff..., unlike fused bodyCSE. C++17 grows323 B. Pointer-element view same307 B. Member Grow helper same114-byte residue; extracted allocator function pointer307 B. Canonical allocator ABI preserved. Needs stronger real helper IR rather than more arithmetic spelling.
```cpp
struct IAllocator_415AEB00;
struct AllocatorVtbl_1400959F0 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_1400959F0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_1400959F0 { unsigned long long a; };
struct Array_1400959F0 { Element_1400959F0* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1;void Grow_1402CA6E0(unsigned long long); };
inline void Array_1400959F0::Grow_1402CA6E0(unsigned long long extra){auto p=this;unsigned long long capacity=p->nCapacity,required=capacity+extra;if(required>capacity){unsigned long long half=p->nCapacity>>1;unsigned long long grow=extra;if(half+capacity>=required)grow=half;grow+=capacity;p->nCapacity=grow;auto allocator=sub_0000000140BB4BD0();auto allocate=allocator->pVtbl->Allocate;auto fresh=(Element_1400959F0*)allocate(allocator,grow*8,16);auto dest=fresh;for(auto src=p->pData,end=src+p->nCount;src!=end;++src,++dest)*dest=*src;auto memory=p->pData;if(!p->bNotOwned){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);}p->bNotOwned=0;p->pData=fresh;}}
// Appends a pointer-sized value while retaining an aliased source across growth.
// 0x00000001402CA6E0
void sub_00000001402CA6E0(Array_1400959F0* p,Element_1400959F0* value){auto old=p->pData;unsigned long long index=value-old;if(p->nCount==p->nCapacity){p->Grow_1402CA6E0(1);old=p->pData;}auto dest=old+p->nCount;if(index<p->nCount)value=old+index;*dest=*value;++p->nCount;}

```
