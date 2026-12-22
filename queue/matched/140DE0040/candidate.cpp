// 0x0000000140DE0040
int sub_0000000140DE0040(void* p)
{
    void* q = *reinterpret_cast<void**>(reinterpret_cast<char*>(p) + 0x20);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x54) = 0;
    if (q)
        ++*reinterpret_cast<int*>(reinterpret_cast<char*>(q) + 8);
    return 0;
}
