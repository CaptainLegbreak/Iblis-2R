// 0x0000000140891030  forwards its six arguments to 0x140890740 with the three format letters 's', 'd', 'd'
// D2R-only (widget UI text formatting wrapper).

void sub_0000000140890740(void* p1, void* p2, void* p3, void* p4, int n5, int n6, char c1, char c2, char c3);   // 0x0000000140890740

// 0x0000000140891030
void sub_0000000140891030(void* p1, void* p2, void* p3, void* p4, int n5, int n6)
{
    sub_0000000140890740(p1, p2, p3, p4, n5, n6, 's', 'd', 'd');
}
