// D2R-only: when the check passes, sets the widget's value to 0. Written from the disassembly.

bool sub_0000000140077E10();   // 0x0000000140077E10
void* sub_00000001401F6040();   // 0x00000001401F6040
void sub_0000000140873B00(void* pWidget, int nValue);   // 0x0000000140873B00

// 0x00000001414FC120
void sub_00000001414FC120()
{
    if (sub_0000000140077E10())
    {
        if (void* pWidget = sub_00000001401F6040())
        {
            sub_0000000140873B00(pWidget, 0);
        }
    }
}
