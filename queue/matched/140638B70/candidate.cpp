
#include <xmmintrin.h>
#include <utility>

struct Vector4_140638B70{float x,y,z,w;};
struct Row_140638B70{Vector4_140638B70 first,second,third,fourth,fifth,sixth;};
struct Object_140638B70{char unknown0[0x38];Row_140638B70* pRows;};
// 0x0000000140638B70
void sub_0000000140638B70(Object_140638B70* p,unsigned long long i,unsigned long long j){std::swap(p->pRows[i],p->pRows[j]);}
