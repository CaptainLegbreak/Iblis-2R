void sub_00000001410F0760(void* p1, char* p2, char* p3);   // 0x00000001410F0760

// 0x00000001410F5220
void sub_00000001410F5220(char* pThis)
{
    sub_00000001410F0760(*(void**)(pThis + 8), pThis + 0x10, pThis + 0x28);
}
