extern "C" void* memcpy(void* dst, const void* src, unsigned __int64 n);
#pragma intrinsic(memcpy)
struct E { char b[0x20]; };
struct Src { E* data; unsigned __int64 count; };
struct A { void* v; Src* src; };
struct B { void* v; void* dst; };

// 0x00000001409CCBF0
void sub_00000001409CCBF0(A* a, B** b)
{
    memcpy((*b)->dst, a->src->data, a->src->count * sizeof(E));
}
