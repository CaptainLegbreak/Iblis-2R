int sub_00000001400E7D40(char*, const char*, ...);   // 0x00000001400E7D40
// 0x0000000140DCE040
int sub_0000000140DCE040(void* p, void* unused, int* out, void* logger)
{
    char* q = reinterpret_cast<char*>(p) + 0x1a8;
    if (!p) q = reinterpret_cast<char*>(0x1e0);
    *out = *reinterpret_cast<int*>(q);
    sub_00000001400E7D40(static_cast<char*>(logger), "%.02f", static_cast<double>(*reinterpret_cast<float*>(q)));
    return 0;
}
