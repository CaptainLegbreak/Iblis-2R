struct Display_140A1B320;
struct Device_140A1B0F0;
struct Window_140A1B320;
Display_140A1B320* sub_0000000140A1B320(Device_140A1B0F0* pThis, Window_140A1B320* pWindow);   // 0x0000000140A1B320

// 0x0000000140A3B960
void sub_0000000140A3B960(char* p1, char* p2)
{
    sub_0000000140A1B320((Device_140A1B0F0*)(*(void**)(p1 + 0x28)), (Window_140A1B320*)(p2 + 0x8));
}
