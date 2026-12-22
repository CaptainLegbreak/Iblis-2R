void sub_0000000140DB6C40(void* a, int b, int c, int d);   // 0x0000000140DB6C40
// 0x140DBF360
int sub_0000000140DBF360(void* p, void* h)
{
    char* q = reinterpret_cast<char*>(p) + 0xc1b8;
    if (!p) q = reinterpret_cast<char*>(0xc1f0);
    if (*reinterpret_cast<void**>(q) != 0)
    {
        char* r = reinterpret_cast<char*>(p) + 0xc1c4;
        if (!p) r = reinterpret_cast<char*>(0xc1fc);
        sub_0000000140DB6C40(h, 0, 0x4000, *reinterpret_cast<int*>(r) * 0x14048);
    }
    return 0;
}
