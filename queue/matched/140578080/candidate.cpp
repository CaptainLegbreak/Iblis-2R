
#include <xmmintrin.h>
#include <utility>
struct Row_140578080{__m128 first,second,third,fourth,fifth,sixth;};
struct Object_140578080{char unknown0[0x38];Row_140578080* pRows;};
// 0x0000000140578080
void sub_0000000140578080(Object_140578080* p,unsigned long long i,unsigned long long j){std::swap(p->pRows[i],p->pRows[j]);}
