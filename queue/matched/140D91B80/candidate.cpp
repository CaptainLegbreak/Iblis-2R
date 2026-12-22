// 0x0000000140D91B80
int sub_0000000140D91B80(void* p, long long* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<long long*>(reinterpret_cast<char*>(p) + 0x188);
    return 0;
}
