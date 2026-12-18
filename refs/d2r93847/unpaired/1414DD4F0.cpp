// D2R-only: a panel's close: clears the open flag, tears its parts down and runs the widget base's. Written from the
// disassembly.

extern bool g_0000000143BBDFFC;   // 0x0000000143BBDFFC

void sub_00000001414DE0D0();   // 0x00000001414DE0D0
void sub_00000001414DC9A0(void* pPanel);   // 0x00000001414DC9A0
void sub_00000001408569A0(void* pObject);   // 0x00000001408569A0

// 0x00000001414DD4F0
void sub_00000001414DD4F0(void* pPanel)
{
    g_0000000143BBDFFC = false;
    sub_00000001414DE0D0();
    sub_00000001414DC9A0(pPanel);
    sub_00000001408569A0(pPanel);
}
