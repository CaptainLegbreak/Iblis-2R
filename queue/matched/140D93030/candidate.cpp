// 0x0000000140D93030
int sub_0000000140D93030(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0xb8);
    return 0;
}
