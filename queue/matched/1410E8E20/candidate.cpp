void sub_00000001410E8780(void* p1, char* p2, char* p3);   // 0x00000001410E8780

// 0x00000001410E8E20
void sub_00000001410E8E20(char* pThis)
{
    sub_00000001410E8780(*(void**)(pThis + 8), pThis + 0x10, pThis + 0x30);
}
