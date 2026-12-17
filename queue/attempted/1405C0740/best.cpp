struct Inner_1401B0130;struct Array_1401B0130;
void sub_00000001408F88A0(Inner_1401B0130*,const Inner_1401B0130*); // 0x00000001408F88A0
void sub_00000001401B05F0(Array_1401B0130*,const Array_1401B0130*); // 0x00000001401B05F0
struct Inner_1401B0130{unsigned long long body[14];Inner_1401B0130(const Inner_1401B0130&other){sub_00000001408F88A0(this,&other);}};
struct Array{void*data;unsigned long long size,capacity;char inlineData[0x1c0];Array(){data=inlineData;size=0;capacity=0x8000000000000004ull;}};
struct Record{int id;Inner_1401B0130 inner;Array array;Record(const Record&other):id(other.id),inner(other.inner){sub_00000001401B05F0(reinterpret_cast<Array_1401B0130*>(&array),reinterpret_cast<const Array_1401B0130*>(&other.array));}};
#include <new>
// Non-original type names; 0x250stride and0x78 array carrier, inline4*0x70 storage match verified1B0130 element geometry.
// 0x00000001405C0740
Record* sub_00000001405C0740(const Record*first,const Record*last,Record*out){for(;first!=last;++first,++out)new(out)Record(*first);return out;}

