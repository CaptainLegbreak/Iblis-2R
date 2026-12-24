// 0x0000000140D10A30
int sub_0000000140D10A30(void* p, int* out)
{
    if (!out)
        return 0x25;
    *out = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x38);
    return 0;
}
