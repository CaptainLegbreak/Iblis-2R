void* sub_00000001409DB0E0(void* p1, void* p2, int n3, void* p4, int n5);   // 0x00000001409DB0E0

// 0x00000001409DB6F0
void* sub_00000001409DB6F0(void* p1, void* p2, int n3, void* p4)
{
    return sub_00000001409DB0E0(p1, p2, n3 != 1 ? n3 : 0, p4, 0);
}
