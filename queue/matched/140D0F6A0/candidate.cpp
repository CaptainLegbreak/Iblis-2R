// 0x0000000140D0F6A0
int sub_0000000140D0F6A0(void* p, long long* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<long long*>(reinterpret_cast<char*>(p) + 0x1c8);
    return 0;
}
