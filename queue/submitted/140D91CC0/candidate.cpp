// 0x0000000140D91CC0
int sub_0000000140D91CC0(void* p, int* a, int* b)
{
    if (a)
        *a = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x84);
    if (b)
        *b = *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x88);
    return 0;
}
