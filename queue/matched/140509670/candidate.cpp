
#include <xmmintrin.h>
#include <utility>
struct Row_140509670{__m128 first,second,third,fourth,fifth,sixth;};
struct Object_140509670{char unknown0[0x38];Row_140509670* pRows;};
// 0x0000000140509670
void sub_0000000140509670(Object_140509670* p,unsigned long long i,unsigned long long j){std::swap(p->pRows[i],p->pRows[j]);}
