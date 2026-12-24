typedef unsigned long long size_t;

// 0x0000000140B19EF0
size_t sub_0000000140B19EF0(const char* s, size_t len, size_t buckets)
{
    size_t h = 5381;
    for (const char* e = s + len; s < e; ++s)
        h = (h * 33) ^ *s;
    return h % buckets;
}
