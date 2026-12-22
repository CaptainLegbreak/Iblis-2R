// 0x0000000140D9FDC0
int sub_0000000140D9FDC0(void* p, int* a, int* b, int* c, int* d)
{
    if (a)
        *a = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x1a4);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x1a0);
    if (c)
        *c = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x1a8);
    if (d)
        *d = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x1ac);
    return 0;
}
