void sub_00000001409D2540(void* a1, void* a2, void* a3);   // 0x00000001409D2540

// 0x00000001409D38D0
void sub_00000001409D38D0(char* p1, void* p2, char* p3)
{
    sub_00000001409D2540(p1 + 0x8, p2, *(void**)p3);
}
