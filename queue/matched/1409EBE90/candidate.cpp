struct Device_1409B8DE0;
struct Set_1409B8DE0;
void sub_00000001409B8DE0(Device_1409B8DE0* pDevice, Set_1409B8DE0* pSet);   // 0x00000001409B8DE0

// 0x00000001409EBE90
void sub_00000001409EBE90(char* p1)
{
    sub_00000001409B8DE0((Device_1409B8DE0*)(*(void**)(p1 + 0x8)), (Set_1409B8DE0*)(*(void**)(p1 + 0x10)));
}
