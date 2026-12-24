#include <new>
struct Array_1408E3320{void*data;unsigned long long size,capacity;Array_1408E3320():data(nullptr),size(0),capacity(0){}Array_1408E3320&operator=(Array_1408E3320&);};
void sub_0000000140208280(Array_1408E3320*,Array_1408E3320*); // 0x0000000140208280
inline Array_1408E3320& Array_1408E3320::operator=(Array_1408E3320&other){sub_0000000140208280(this,&other);return *this;}
struct OtherArray{void*data;unsigned long long size,capacity;OtherArray():data(nullptr),size(0),capacity(0){}OtherArray&operator=(OtherArray&);};
void sub_00000001407D6370(OtherArray*,OtherArray*); // 0x00000001407D6370
inline OtherArray&OtherArray::operator=(OtherArray&other){sub_00000001407D6370(this,&other);return *this;}
struct Element{int id;unsigned char kind;char unknown[7];Array_1408E3320 first;OtherArray second;Element(Element&other):id(other.id),kind(other.kind){first=other.first;second=other.second;}};
// Non-original typed construction range for observed two array members; no guessed destruction.
// 0x00000001407D6820
Element* sub_00000001407D6820(Element*first,Element*last,Element*out){for(;first!=last;++first,++out)new(out)Element(*first);return out;}
