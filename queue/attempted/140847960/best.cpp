#include <new>
struct Array_140956050{void*data;unsigned long long size,capacity;Array_140956050():data(nullptr),size(0),capacity(0){}Array_140956050&operator=(Array_140956050&);};
void sub_000000014024D5D0(Array_140956050*,Array_140956050*); // 0x000000014024D5D0
inline Array_140956050& Array_140956050::operator=(Array_140956050&other){sub_000000014024D5D0(this,&other);return *this;}
struct OtherArray{void*data;unsigned long long size,capacity;OtherArray():data(nullptr),size(0),capacity(0){}OtherArray&operator=(OtherArray&);};
void sub_00000001408474B0(OtherArray*,OtherArray*); // 0x00000001408474B0
inline OtherArray&OtherArray::operator=(OtherArray&other){sub_00000001408474B0(this,&other);return *this;}
struct Element{int id;unsigned char kind;char unknown[7];Array_140956050 first;OtherArray second;Element(Element&other):id(other.id),kind(other.kind){first=other.first;second=other.second;}};
// Non-original typed construction range for observed two array members; no guessed destruction.
// 0x0000000140847960
Element* sub_0000000140847960(Element*first,Element*last,Element*out){for(;first!=last;++first,++out)new(out)Element(*first);return out;}
