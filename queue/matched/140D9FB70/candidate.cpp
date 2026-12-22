// 0x0000000140D9FB70
int sub_0000000140D9FB70(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x108);
    return 0;
}
