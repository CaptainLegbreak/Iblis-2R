// Forwards its arguments to sub_000000014159507C, moving the first to the fifth place and adding a final 1.
int sub_000000014159507C(const void* p2, int n3, int n4, int n5, void* p1, int nFlag);   // 0x000000014159507C

// 0x0000000141595BFC
int sub_0000000141595BFC(void* p1, const void* p2, int n3, int n4, int n5)
{
    return sub_000000014159507C(p2, n3, n4, n5, p1, 1);
}
