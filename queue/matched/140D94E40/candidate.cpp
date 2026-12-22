// 0x0000000140D94E40
int sub_0000000140D94E40(void* p, long long* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<long long*>(reinterpret_cast<char*>(p) + 0x178);
    return 0;
}
