
## 2r-lanes0406-esk (esk), 2026-12-16 22:22:55

Original-image compatibility: authenticated original88ea guarded runner; recovered/missing ranges excluded. Full brief and canonical callees reviewed.

## Final bounded structural probes
Virtual allocator and direct table call give 310/309 B: native moves allocator to RCX before argument setup, uses RAX vtable and 3-byte CALL [RAX+8]; ours moves RCX last and uses R9 vtable, adding one REX byte. Cached explicit function pointer grows313 B; direct table expression310; Set via bitfield311; Set returning input310; conditional inline/heap selection310. Real matched allocator BB4A70 confirms both size/alignment unsigned64, so no unjustified formal narrowing tested. Best honest native-shaped source is virtual-allocate.cpp, copied below. Need actual callable/allocator inline source IR rather than more inert spellings.

Original-image compatibility: guarded runner SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; excluded recovered pages not read.

```cpp
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Info_14007BF60 {unsigned long long size,alignment;bool policy;};
struct Action_14007BF60 {virtual void Destroy(int);virtual void Slot1();virtual Info_14007BF60 GetInfo()const;virtual void MoveTo(void*);};
struct Callable_14007BF60 {union {Tagged14005F1C0 tag;unsigned char storage[40];};
 Action_14007BF60* Get(){if(tag.bHeap)return (Action_14007BF60*)(tag.nValue&~1ull);return (Action_14007BF60*)this;}
 void Clear(){auto object=Get();if(object){object->Destroy(0);sub_000000014005EF70(&tag);}}
 void Set(void* object){tag.nValue=(unsigned long long)object|1;}
 Callable_14007BF60& operator=(Callable_14007BF60&&);
};
inline bool Fits_14007BF60(const Info_14007BF60& info){return info.size<=40 && info.alignment<=8;}
__forceinline void* Allocate_14007BF60(unsigned long long size){return sub_0000000140B3AC60()->Allocate(size,16);}
// Moves a type-erased callable, selecting inline relocation or owned-pointer transfer from its metadata.
// 0x000000014007BF60
Callable_14007BF60& Callable_14007BF60::operator=(Callable_14007BF60&& source){Clear();if(auto object=source.Get()){auto info=object->GetInfo();if(info.policy && (Fits_14007BF60(info) || !source.tag.bHeap)){const unsigned long long size=info.size;void* place;if(Fits_14007BF60(info))place=this;else{place=Allocate_14007BF60(size);if(place!=this)Set(place);}object->MoveTo(place);source.Clear();}else {Set(source.Get());source.tag.nValue=1;}}return *this;}

```
