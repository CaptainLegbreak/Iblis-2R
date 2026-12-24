void* sub_00000001409684D0(void* p1, void* p2, int n3, void* p4, int n5);   // 0x00000001409684D0

// 0x0000000140968AE0
void* sub_0000000140968AE0(void* p1, void* p2, int n3, void* p4)
{
    return sub_00000001409684D0(p1, p2, n3 != 1 ? n3 : 0, p4, 0);
}
