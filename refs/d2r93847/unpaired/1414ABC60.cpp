// D2R-only: runs the base step, then the child's at +0x178 when there is one. Written from the disassembly.

struct Unk_1414ABC60
{
    char _unk0x000[0x178];
    void* pChild;                                    // +0x178
};

struct D2UIWidgetStrc;

void sub_0000000140858050(D2UIWidgetStrc* pWidget);   // 0x0000000140858050
void sub_00000001414AA6D0(void* pChild);   // 0x00000001414AA6D0

// 0x00000001414ABC60
void sub_00000001414ABC60(Unk_1414ABC60* pThis)
{
    sub_0000000140858050(reinterpret_cast<D2UIWidgetStrc*>(pThis));   // the widget base
    if (pThis->pChild)
    {
        sub_00000001414AA6D0(pThis->pChild);
    }
}
