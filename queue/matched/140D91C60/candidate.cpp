// 0x0000000140D91C60
int sub_0000000140D91C60(void* p, int* a, int* b, int* c)
{
    if (a)
        *a = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x78);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x7c);
    if (c)
        *c = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x80);
    return 0;
}
