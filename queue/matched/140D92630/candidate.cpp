// 0x0000000140D92630
int sub_0000000140D92630(void* p, long long* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<long long*>(reinterpret_cast<char*>(p) + 0xc0);
    return 0;
}
