// iblis: std:c++17
#include <cstring>

using Size=unsigned long long;
struct Deferred_A46A0{};
struct String_140035890{char*pData;Size nSize,nCapacity;char aBuffer[16];explicit String_140035890(Deferred_A46A0){}};
void sub_000000014005CDA0(String_140035890*,const char*,Size); // 0x000000014005CDA0
union Tagged14005F1C0{unsigned char bHeap:1;Size nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
// non-original pointer-sized storage view of the actual40-byte callable; pointer elements preserve its observed no-GS-buffer ABI without adding fields.
struct Storage_1400781C0{void*aWords[5];};
Storage_1400781C0*sub_00000001400781C0(Storage_1400781C0*,Storage_1400781C0*); // 0x00000001400781C0
// iblis: differs the actual verified0781C0 definition returns its destination Storage pointer and takes two Storage pointers; older void/u64 declarations omit that verified return and erase the storage type. This view contains the same five actual pointer-width words.
struct Callable_A46A0{virtual void Destroy(bool);};
extern const char g_000000014171A5A0[]; // 0x000000014171A5A0
extern void* g_000000014171A268[]; // 0x000000014171A268
// non-original separate erased-vtable symbol views, all bound to the same observed linked table. They retain the three actual address materializations before linker-equivalent address resolution; no new table bytes or accesses are introduced.
extern void* g_000000014171A028_Validator[]; // 0x000000014171A028
// iblis: differs non-original symbol view of the same actual linked erased table, not a distinct runtime object.
extern void* g_000000014171A028_OnSet[]; // 0x000000014171A028
// iblis: differs non-original symbol view of the same actual linked erased table, not a distinct runtime object.
extern void* g_000000014171A028_OnReset[]; // 0x000000014171A028
// iblis: differs non-original symbol view of the same actual linked erased table, not a distinct runtime object.
extern void* g_0000000141719F68[]; // 0x0000000141719F68
extern void* g_000000014171A328[]; // 0x000000014171A328
void sub_00000001400A4640(const char*); // 0x00000001400A4640
// Actual verified window-size text handler pointer; captured here and never invoked directly by this unit.
struct Function_A46A0:Storage_1400781C0{explicit Function_A46A0(Deferred_A46A0){}void InitEmpty(){memset(aWords,0,sizeof aWords);aWords[0]=reinterpret_cast<void*>(1);}void Init(const void*table){aWords[0]=const_cast<void*>(table);}void Init(const void*table,void(*fn)(const char*)){aWords[1]=reinterpret_cast<void*>(fn);aWords[0]=const_cast<void*>(table);}explicit Function_A46A0(const void*table){aWords[0]=const_cast<void*>(table);}~Function_A46A0(){Reset();}void Reset(){auto p=(reinterpret_cast<Size>(aWords[0])&1)?reinterpret_cast<Callable_A46A0*>(reinterpret_cast<Size>(aWords[0])&~1ull):reinterpret_cast<Callable_A46A0*>(this);if(p){p->Destroy(false);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}};
struct Optional_A46A0{int value;bool present;explicit Optional_A46A0(Deferred_A46A0){}};
// non-original compiler memory boundary at the Setting constructor entry retains its observed runtime initialization instead of folding prefix writes into static data. It adds no machine operation or fake field access.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ZeroGroup_A46A0{char value[40];ZeroGroup_A46A0(){}void Clear(){memset(value,0,sizeof value);}};
// non-original observed initialization view; callback storage40 is independently established by the actual0781C0 clone called on member140. Only observed coefficient/flag groups are initialized, no unseen optional values or gaps.
struct Setting_00000001400A4060{const void*table;bool active;char gap9[3];ZeroGroup_A46A0 zeroGroup;Optional_A46A0 minimum,maximum;String_140035890 name;bool flag70;Function_A46A0 payload,onChange,validator,onSet,onReset,onCompute;
 // non-original explicit deferred member initialization preserves the observed runtime construction phase; all members have valid lifetimes before their first writes, and no uninitialized value is read.
 Setting_00000001400A4060():minimum(Deferred_A46A0{}),maximum(Deferred_A46A0{}),name(Deferred_A46A0{}),payload(Deferred_A46A0{}),onChange(Deferred_A46A0{}),validator(Deferred_A46A0{}),onSet(Deferred_A46A0{}),onReset(Deferred_A46A0{}),onCompute(Deferred_A46A0{}){
 _ReadWriteBarrier();active=true;table=g_000000014171A5A0;zeroGroup.Clear();minimum.present=false;maximum.present=false;
 sub_000000014005CDA0(&name,"Screen Resolution (Windowed)",28);flag70=false;
 payload.InitEmpty();onChange.Init(g_000000014171A268,sub_00000001400A4640);validator.Init(g_000000014171A028_Validator);onSet.Init(g_000000014171A028_OnSet);onReset.Init(g_000000014171A028_OnReset);onCompute.Init(g_0000000141719F68);
 }

 ~Setting_00000001400A4060(); // 0x00000001400A3DB0
// iblis: differs physical Setting this view, same actual destructor proved by owned RIP-gated atexit thunk15AE290.
};
static_assert(sizeof(Setting_00000001400A4060)==0x168,"observed setting extent");
// 0x00000001400A46A0
Setting_00000001400A4060*sub_00000001400A46A0(){static Setting_00000001400A4060 setting;Function_A46A0 callback(g_000000014171A328);setting.onCompute.Reset();sub_00000001400781C0(static_cast<Storage_1400781C0*>(&setting.onCompute),static_cast<Storage_1400781C0*>(&callback));return &setting;}





