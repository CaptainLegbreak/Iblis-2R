// Forwards its arguments, without the first, to 0x140F1CD00.
int sub_0000000140F1CD00(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7);   // 0x0000000140F1CD00

// 0x0000000140F1D4C0
int sub_0000000140F1D4C0(void* pUnused, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7)
{
    return sub_0000000140F1CD00(p1, p2, p3, p4, p5, p6, b7);
}
