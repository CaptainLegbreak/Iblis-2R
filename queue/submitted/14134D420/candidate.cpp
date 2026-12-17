using U64=unsigned long long;
struct Storage_1400781C0{U64 aWords[5];};
Storage_1400781C0*sub_00000001400781C0(Storage_1400781C0*,Storage_1400781C0*); // 0x00000001400781C0
// iblis: differs Actual Storage_1400781C0* result and mutable Storage prefix parameters are copied from verified781C0 definition; older void(u64*,constu64*) declarations are weaker erased physical ABI views of this exact clone helper.
union Tagged14005F1C0{unsigned char bHeap:1;U64 nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Target_Callback{virtual void Destroy(int);};
struct Callback:Storage_1400781C0{Callback(const Callback&source){aWords[0]=1;sub_00000001400781C0(this,const_cast<Callback*>(&source));}void Reset(){auto target=(*reinterpret_cast<const unsigned char*>(this)&1)?reinterpret_cast<Target_Callback*>(aWords[0]&~1ull):reinterpret_cast<Target_Callback*>(this);if(target){target->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}~Callback(){Reset();}};
#include <new>
struct _RTL_SRWLOCK{void*Ptr;};extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Array_C2D740;void sub_0000000140C2D740(Array_C2D740*,U64); // 0x0000000140C2D740
struct Array_134D420{Callback*data;U64 size,capacity:63,notOwned:1;};
struct Owner_134D420{char prefix[0x148];_RTL_SRWLOCK lock;Array_134D420 array;void sub_000000014134D420(Callback value);};
// observed40B callable array and SRW lock. Source is genuinely owned by-value callback, destroyed after lock release.
// 0x000000014134D420
void Owner_134D420::sub_000000014134D420(Callback value){AcquireSRWLockExclusive(&lock);auto a=&array;U64 index=(reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(a->data))/40;if(a->size==a->capacity)sub_0000000140C2D740(reinterpret_cast<Array_C2D740*>(a),a->capacity+1);auto dest=a->data+a->size;auto source=index<a->size?a->data+index:&value;new(dest)Callback(*source);++a->size;ReleaseSRWLockExclusive(&lock);}
