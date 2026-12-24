#include <cstring>

typedef unsigned long long size_t;

// 0x0000000140B19F20
int sub_0000000140B19F20(const void* a, size_t alen, const void* b, size_t blen)
{
    return alen == blen && memcmp(a, b, alen) == 0;
}
