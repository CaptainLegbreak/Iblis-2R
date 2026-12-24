// Forwards its arguments to sub_00000001415068F8, moving the first to the fifth place and adding a final 1.
int sub_00000001415068F8(const void* p2, int n3, int n4, int n5, void* p1, int nFlag);   // 0x00000001415068F8

// 0x0000000141507120
int sub_0000000141507120(void* p1, const void* p2, int n3, int n4, int n5)
{
    return sub_00000001415068F8(p2, n3, n4, n5, p1, 1);
}
