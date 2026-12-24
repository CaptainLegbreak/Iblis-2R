
#include <xmmintrin.h>
#include <utility>

struct Vector4_1405C9200{float x,y,z,w;};
struct Row_1405C9200{Vector4_1405C9200 first,second,third,fourth,fifth,sixth;};
struct Object_1405C9200{char unknown0[0x38];Row_1405C9200* pRows;};
// 0x00000001405C9200
void sub_00000001405C9200(Object_1405C9200* p,unsigned long long i,unsigned long long j){std::swap(p->pRows[i],p->pRows[j]);}
