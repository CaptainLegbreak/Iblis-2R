// 0x0000000140DE00C0
int sub_0000000140DE00C0(void* p, unsigned char* out)
{
    if (!out)
        return 0x25;
    *out = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 0x4c) >> 5) & 1;
    return 0;
}
