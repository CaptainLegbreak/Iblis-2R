// D2R-only: runs the base update, then the panel's own when the check passes. Written from the disassembly.

void sub_00000001408CD970(void* pObject);   // 0x00000001408CD970
bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_00000001414A9660(void* pThis);   // 0x00000001414A9660

// 0x00000001414A87A0
void sub_00000001414A87A0(void* pThis)
{
    sub_00000001408CD970(pThis);
    if (sub_0000000140077E10())
    {
        sub_00000001414A9660(pThis);
    }
}
