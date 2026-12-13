void sub_00000001410F1D30(void* a1, int a2, void* a3, void* a4);   // 0x00000001410F1D30

// 0x00000001410F50F0
void sub_00000001410F50F0(char* p1, int* p2, void* p3)
{
    sub_00000001410F1D30(*(void**)(p1 + 0x8), *p2, p3, p1 + 0x10);
}
