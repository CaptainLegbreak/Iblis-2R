// 0x0000000140E24AC0
void sub_0000000140E24AC0(void* a, void* src, void* b, void* dst)
{
    int* d = reinterpret_cast<int*>(dst);
    int* s = reinterpret_cast<int*>(src);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
