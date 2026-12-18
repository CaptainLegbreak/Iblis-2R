// D2R-only (widget UI): returns 0x1401FACD0's result by value for the widget's +0x30 child when the flag at +0x45A
// is set and the child exists, else for the widget itself. Written from the disassembly.

struct sub_0000000140875A70_Result
{
    sub_0000000140875A70_Result(const sub_0000000140875A70_Result& tOther);   // declared only: built in place
    void* aData[2];
};

struct sub_0000000140875A70_Widget
{
    char _unk0x000[0x30];
    sub_0000000140875A70_Widget* pChild;             // +0x30
    char _unk0x038[0x422];
    bool bUseChild;                                  // +0x45A

    sub_0000000140875A70_Result sub_00000001401FACD0();   // 0x00000001401FACD0
    sub_0000000140875A70_Result sub_0000000140875A70();
};

// 0x0000000140875A70
sub_0000000140875A70_Result sub_0000000140875A70_Widget::sub_0000000140875A70()
{
    if (bUseChild && pChild)
    {
        return pChild->sub_00000001401FACD0();
    }

    return sub_00000001401FACD0();
}
