// 0x0000000140D94410
int sub_0000000140D94410(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x2c);
    return 0;
}
