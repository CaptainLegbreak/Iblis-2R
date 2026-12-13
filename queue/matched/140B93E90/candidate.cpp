typedef unsigned long long size_t;
extern "C" int memcmp(const void* a, const void* b, size_t n);

// 0x0000000140B93E90
int sub_0000000140B93E90(const void* a, size_t alen, const void* b, size_t blen)
{
    return alen == blen && memcmp(a, b, alen) == 0;
}
