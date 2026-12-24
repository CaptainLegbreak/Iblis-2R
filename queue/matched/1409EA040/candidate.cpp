struct Display_1409A8710;
struct Device_1409A84E0;
struct Window_1409A8710;
Display_1409A8710* sub_00000001409A8710(Device_1409A84E0* pThis, Window_1409A8710* pWindow);   // 0x00000001409A8710

// 0x00000001409EA040
void sub_00000001409EA040(char* p1, char* p2)
{
    sub_00000001409A8710((Device_1409A84E0*)(*(void**)(p1 + 0x20)), (Window_1409A8710*)(p2 + 0x8));
}
