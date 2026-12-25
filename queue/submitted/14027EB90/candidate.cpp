// iblis: std:c++17
#include <new>
// Non-original prefix and eight-element small-array model; element extentE0 and copy-range boundary follow actual calls.
struct Entry_140078610{char p[0xD0];};struct Subobject{unsigned long long n0;char p[0x38];Subobject(const Subobject&); // 0x000000014027EDF0
};
Entry_140078610* sub_000000014027E8A0(const Entry_140078610*,const Entry_140078610*,Entry_140078610*); // 0x000000014027E8A0
struct IAllocator_415AEB00{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct SmallArray{Entry_140078610* data;unsigned long long count,capacity;Entry_140078610 buffer[8];const Entry_140078610* begin()const{return data;} const Entry_140078610* end()const{return data+count;} SmallArray(const SmallArray& other):data(buffer),count(0),capacity(0x8000000000000008ULL){auto last=other.count+other.data;auto first=other.data;auto length=last-first;if(length){if((unsigned long long)length>8){auto a=sub_0000000140B3AC60();data=(Entry_140078610*)a->Allocate(length*sizeof(Entry_140078610),16);capacity=(unsigned long long)length&0x7fffffffffffffffULL;}sub_000000014027E8A0(first,last,data);count=length;}}};
struct Owner{int a,b,c,d,e,f,g;Subobject sub;SmallArray values;Owner(const Owner&);};
// 0x000000014027EB90
Owner::Owner(const Owner& other):a(other.a),b(other.b),c(other.c),d(other.d),e(other.e),f(other.f),g(other.g),sub(other.sub),values(other.values){}




