// iblis: std:c++17
#include <new>
// Non-original prefix and eight-element small-array model; element extentE0 and copy-range boundary follow actual calls.
struct Element{char p[0xe0];};struct Subobject{char p[0x40];Subobject(const Subobject&); // 0x000000014027EDF0
};
void sub_000000014027E8A0(const Element*,const Element*,Element*); // 0x000000014027E8A0
struct IAllocator_415AEB00{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct SmallArray{Element* data;unsigned long long count,capacity;Element buffer[8];SmallArray(const SmallArray& other):data(buffer),count(0),capacity(0x8000000000000008ULL){auto first=other.data;auto last=other.count+first;auto length=last-first;if(length){if((unsigned long long)length>8){auto a=sub_0000000140B3AC60();data=(Element*)a->Allocate(length*sizeof(Element),16);capacity=(unsigned long long)length&0x7fffffffffffffffULL;}sub_000000014027E8A0(first,last,data);count=length;}}};
struct Owner{int a,b,c,d,e,f;Subobject sub;SmallArray values;Owner(const Owner&);};
// 0x000000014027EB90
Owner::Owner(const Owner& other):a(other.a),b(other.b),c(other.c),d(other.d),e(other.e),f(other.f),sub(other.sub),values(other.values){}




