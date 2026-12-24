struct Inner_1401727E0;struct Array_1401727E0;
void sub_00000001408874B0(Inner_1401727E0*,const Inner_1401727E0*); // 0x00000001408874B0
void sub_0000000140172CA0(Array_1401727E0*,const Array_1401727E0*); // 0x0000000140172CA0
struct Inner_1401727E0{unsigned long long body[14];Inner_1401727E0(const Inner_1401727E0&other){sub_00000001408874B0(this,&other);}};
struct Array{void*data;unsigned long long size,capacity;char inlineData[0x1c0];Array(){data=inlineData;size=0;capacity=0x8000000000000004ull;}};
struct Record{int id;Inner_1401727E0 inner;Array array;Record(const Record&other):id(other.id),inner(other.inner){sub_0000000140172CA0(reinterpret_cast<Array_1401727E0*>(&array),reinterpret_cast<const Array_1401727E0*>(&other.array));}};
#include <new>
// Non-original type names; 0x250stride and0x78 array carrier, inline4*0x70 storage match verified1B0130 element geometry.
// 0x0000000140551CD0
Record* sub_0000000140551CD0(const Record*first,const Record*last,Record*out){for(;first!=last;++first,++out)new(out)Record(*first);return out;}

