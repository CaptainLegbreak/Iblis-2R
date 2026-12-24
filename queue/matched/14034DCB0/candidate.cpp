// iblis: std:c++17
#include <string.h>
#include <memory>
#include <emmintrin.h>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// non-original: physical virtual allocator ABI includes its proved size/alignment formals.
struct Allocator_14034DCB0 {virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
// non-original: packed12-byte bit-preserving record view; the first8 bytes are transferred as double without arithmetic.
#pragma pack(push,4)
struct Item_14034DCB0 {double bits;int last;};
#pragma pack(pop)
struct List_14034DCB0 {Item_14034DCB0* data;unsigned long long size,header;char inlineBytes[192];Item_14034DCB0* End() const{return reinterpret_cast<Item_14034DCB0*>(reinterpret_cast<char*>(data)+size*sizeof(Item_14034DCB0));}List_14034DCB0(const List_14034DCB0& o){header=0x8000000000000010ull;size=0;data=(Item_14034DCB0*)inlineBytes;auto last=o.End();auto first=o.data;auto count=(unsigned long long)(last-first);if(count){if(count>16){auto allocator=reinterpret_cast<Allocator_14034DCB0*>(sub_0000000140B3AC60());data=(Item_14034DCB0*)allocator->Allocate(count*12,16);header=count&0x7fffffffffffffffull;}auto q=data;for(auto p=first;p!=last;++p,++q)new(q)Item_14034DCB0(*p);size=count;}}};
struct Storage_14006E5A0 {unsigned long long aWords[5];};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0*,Storage_14006E5A0*); // 0x000000014006E5A0
#pragma pack(push,4)
struct Head_14034DCB0 {unsigned a;unsigned short b;char pad6[2];int c;unsigned char d;char padD[3];int e;unsigned char f;char pad15[3];int v0;int v1;int v2;int v3;int v4;int v5;int v6;int v7;int v8;int v9;Head_14034DCB0(const Head_14034DCB0& o):a(o.a),b(o.b),c(o.c),d(o.d),e(o.e),f(o.f),v0(o.v0),v1(o.v1),v2(o.v2),v3(o.v3),v4(o.v4),v5(o.v5),v6(o.v6),v7(o.v7),v8(o.v8),v9(o.v9){}};
struct Tail_14034DCB0 {int v0;int v1;int v2;int v3;int v4;int v5;int v6;int v7;int v8;unsigned long long unaligned;int value144;unsigned char flag148,flag149;char pad14a[2];int value14c,value150;char pad154[4];};
#pragma pack(pop)
struct Damage_14034DCB0 {Head_14034DCB0 head;List_14034DCB0 list;Tail_14034DCB0 tail;Storage_14006E5A0 callback;Damage_14034DCB0(const Damage_14034DCB0&);};
// 0x000000014034DCB0
Damage_14034DCB0::Damage_14034DCB0(const Damage_14034DCB0& other):head(other.head),list(other.list){
 tail.v0=other.tail.v0;tail.v1=other.tail.v1;tail.v2=other.tail.v2;tail.v3=other.tail.v3;tail.v4=other.tail.v4;tail.v5=other.tail.v5;tail.v6=other.tail.v6;tail.v7=other.tail.v7;tail.v8=other.tail.v8;tail.unaligned=other.tail.unaligned;tail.value144=other.tail.value144;tail.flag148=other.tail.flag148;tail.flag149=other.tail.flag149;tail.value14c=other.tail.value14c;tail.value150=other.tail.value150;
 callback.aWords[0]=1;sub_000000014006E5A0(&callback,(Storage_14006E5A0*)&other.callback);
}
