// 0x0000000140D1BB40
int sub_0000000140D1BB40(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0xa0);
    return 0;
}
