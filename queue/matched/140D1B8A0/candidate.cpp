// 0x0000000140D1B8A0
int sub_0000000140D1B8A0(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x108);
    return 0;
}
