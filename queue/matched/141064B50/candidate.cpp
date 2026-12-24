void sub_00000001410644B0(void* p1, char* p2, char* p3);   // 0x00000001410644B0

// 0x0000000141064B50
void sub_0000000141064B50(char* pThis)
{
    sub_00000001410644B0(*(void**)(pThis + 8), pThis + 0x10, pThis + 0x30);
}
