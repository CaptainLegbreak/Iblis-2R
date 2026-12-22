void sub_0000000140DB6C40(void* a, int b, int c, int d);   // 0x0000000140DB6C40
// 0x140DB58C0
int sub_0000000140DB58C0(void* p, void* h)
{
    char* q = reinterpret_cast<char*>(p) + 0x278;
    if (!p) q = reinterpret_cast<char*>(0x2b0);
    if (*reinterpret_cast<void**>(q) != 0)
    {
        char* r = reinterpret_cast<char*>(p) + 0x280;
        if (!p) r = reinterpret_cast<char*>(0x2b8);
        sub_0000000140DB6C40(h, 0, 0x4000, *reinterpret_cast<int*>(r) + 0x10);
    }
    return 0;
}
