// iblis: std:c++17
#include <string.h>
#include <memory>
#include <emmintrin.h>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// non-original: physical virtual allocator ABI includes its proved size/alignment formals.
struct Allocator_1403991D0 {virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
// non-original: packed12-byte bit-preserving record view; the first8 bytes are transferred as double without arithmetic.
#pragma pack(push,4)
struct Item_1403991D0 {double bits;int last;};
#pragma pack(pop)
struct List_1403991D0 {Item_1403991D0* data;unsigned long long size,header;char inlineBytes[192];Item_1403991D0* End() const{return reinterpret_cast<Item_1403991D0*>(reinterpret_cast<char*>(data)+size*sizeof(Item_1403991D0));}List_1403991D0(const List_1403991D0& o){header=0x8000000000000010ull;size=0;data=(Item_1403991D0*)inlineBytes;auto first=o.data;auto last=o.End();auto count=(unsigned long long)(last-first);if(count){if(count>16){auto allocator=reinterpret_cast<Allocator_1403991D0*>(sub_0000000140BB4BD0());data=(Item_1403991D0*)allocator->Allocate(count*12,16);header=count&0x7fffffffffffffffull;}auto q=data;for(auto p=first;p!=last;++p,++q)new(q)Item_1403991D0(*p);size=count;}}};
struct Storage_1400781C0 {unsigned long long aWords[5];};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0*,Storage_1400781C0*); // 0x00000001400781C0
#pragma pack(push,4)
struct Head_1403991D0 {unsigned a;unsigned short b;char pad6[2];int c;unsigned char d;char padD[3];int e;unsigned char f;char pad15[3];int v0;int v1;int v2;int v3;int v4;int v5;int v6;int v7;int v8;int v9;Head_1403991D0(const Head_1403991D0& o):a(o.a),b(o.b),c(o.c),d(o.d),e(o.e),f(o.f),v0(o.v0),v1(o.v1),v2(o.v2),v3(o.v3),v4(o.v4),v5(o.v5),v6(o.v6),v7(o.v7),v8(o.v8),v9(o.v9){}};
struct Tail_1403991D0 {int v0;int v1;int v2;int v3;int v4;int v5;int v6;int v7;int v8;unsigned long long unaligned;int value144;unsigned char flag148,flag149;char pad14a[2];int value14c,value150;char pad154[4];};
#pragma pack(pop)
struct Damage_1403991D0 {Head_1403991D0 head;List_1403991D0 list;Tail_1403991D0 tail;Storage_1400781C0 callback;Damage_1403991D0(const Damage_1403991D0&);};
// 0x00000001403991D0
Damage_1403991D0::Damage_1403991D0(const Damage_1403991D0& other):head(other.head),list(other.list){
 tail.v0=other.tail.v0;tail.v1=other.tail.v1;tail.v2=other.tail.v2;tail.v3=other.tail.v3;tail.v4=other.tail.v4;tail.v5=other.tail.v5;tail.v6=other.tail.v6;tail.v7=other.tail.v7;tail.v8=other.tail.v8;tail.unaligned=other.tail.unaligned;tail.value144=other.tail.value144;tail.flag148=other.tail.flag148;tail.flag149=other.tail.flag149;tail.value14c=other.tail.value14c;tail.value150=other.tail.value150;
 callback.aWords[0]=1;sub_00000001400781C0(&callback,const_cast<Storage_1400781C0*>(&other.callback));
}
