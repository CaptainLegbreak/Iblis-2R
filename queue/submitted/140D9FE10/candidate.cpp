// 0x0000000140D9FE10
int sub_0000000140D9FE10(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0xa0);
    return 0;
}
