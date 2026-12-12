void sub_00000001409B4F70(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409B4F70
void sub_0000000140EE9AD0(char* p);   // 0x0000000140EE9AD0

// 0x0000000140936DC0
void sub_0000000140936DC0(char* pThis, void* p2, void* p3, void* p4)
{
    sub_00000001409B4F70(pThis + 8, p2, p3, p4);
    sub_0000000140EE9AD0(pThis + 0x610);
}
