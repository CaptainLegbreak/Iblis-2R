void sub_0000000140DB6C40(void* a, int b, int c, int d);   // 0x0000000140DB6C40
// 0x140DCEF00
int sub_0000000140DCEF00(void* p, void* h)
{
    char* q = reinterpret_cast<char*>(p) + 0x1d0;
    if (!p) q = reinterpret_cast<char*>(0x208);
    if (*reinterpret_cast<void**>(q) != 0)
    {
        char* r = reinterpret_cast<char*>(p) + 0x1dc;
        if (!p) r = reinterpret_cast<char*>(0x214);
        sub_0000000140DB6C40(h, 0, 0x4000, *reinterpret_cast<int*>(r));
    }
    return 0;
}
