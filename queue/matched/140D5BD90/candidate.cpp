// 0x0000000140D5BD90
int sub_0000000140D5BD90(void* p)
{
    void* q = *reinterpret_cast<void**>(reinterpret_cast<char*>(p) + 0x20);
    if (q)
        ++*reinterpret_cast<int*>(reinterpret_cast<char*>(q) + 8);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x54) = 0;
    return 0;
}
