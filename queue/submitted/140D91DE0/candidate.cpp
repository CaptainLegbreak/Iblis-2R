// 0x0000000140D91DE0
int sub_0000000140D91DE0(void* p, long long* a, int* b)
{
    if (a)
        *a = *reinterpret_cast<long long*>(reinterpret_cast<char*>(p) + 0x98);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0xa0);
    return 0;
}
