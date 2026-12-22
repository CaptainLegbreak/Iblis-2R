// 0x0000000140D91BF0
int sub_0000000140D91BF0(void* p, int* a, int* b, int* c, int* d)
{
    if (a)
        *a = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x68);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x64);
    if (c)
        *c = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x6c);
    if (d)
        *d = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x70);
    return 0;
}
