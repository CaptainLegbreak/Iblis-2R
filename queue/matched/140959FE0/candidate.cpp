#include <cstring>

struct E { char b[0x20]; };
struct Src { E* data; unsigned __int64 count; };
struct A { void* v; Src* src; };
struct B { void* v; void* dst; };

// 0x0000000140959FE0
void sub_0000000140959FE0(A* a, B** b)
{
    memcpy((*b)->dst, a->src->data, a->src->count * sizeof(E));
}
