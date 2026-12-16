// Forwards all seven arguments to sub_0000000140AD9270 with its last flag set.
void* sub_0000000140AD9270(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7, bool bFlag);   // 0x0000000140AD9270

// 0x0000000140AD9500
void* sub_0000000140AD9500(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7)
{
    return sub_0000000140AD9270(p1, p2, p3, p4, p5, p6, p7, true);
}
