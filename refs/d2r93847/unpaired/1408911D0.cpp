// 0x00000001408911D0  forwards its six arguments to 0x14088F290 with the three format letters 'd', 'd', 'd'
// D2R-only (widget UI text formatting wrapper).

void sub_000000014088F290(void* p1, void* p2, void* p3, void* p4, int n5, int n6, char c1, char c2, char c3);   // 0x000000014088F290

// 0x00000001408911D0
void sub_00000001408911D0(void* p1, void* p2, void* p3, void* p4, int n5, int n6)
{
    sub_000000014088F290(p1, p2, p3, p4, n5, n6, 'd', 'd', 'd');
}
