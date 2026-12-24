// Forwards its arguments to sub_00000001415069BC, moving the first to the fifth place and adding a final 1.
int sub_00000001415069BC(const void* p2, int n3, int n4, int n5, void* p1, int nFlag);   // 0x00000001415069BC

// 0x000000014150753C
int sub_000000014150753C(void* p1, const void* p2, int n3, int n4, int n5)
{
    return sub_00000001415069BC(p2, n3, n4, n5, p1, 1);
}
