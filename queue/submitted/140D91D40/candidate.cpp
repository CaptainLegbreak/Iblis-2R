// 0x0000000140D91D40
int sub_0000000140D91D40(void* p, int* a, int* b, int* c)
{
    if (a)
        *a = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x8c);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x90);
    if (c)
        *c = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x94);
    return 0;
}
