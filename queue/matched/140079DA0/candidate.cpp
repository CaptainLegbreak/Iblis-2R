struct sub_000000014002F5E0_Element
{
    char pad0x00[0x0C];
    unsigned int nState;                    // 0x0C
};

extern unsigned char g_0000000141D6826D; // 0x141D6826D
extern int g_0000000141EC15F4;    // 0x0000000141EC15F4
extern int g_0000000141EC1664;    // 0x0000000141EC1664
extern sub_000000014002F5E0_Element g_0000000141E12220[8];   // 0x0000000141E12220
// iblis: differs this function only writes the dword at +0xC of each 16-byte element, which the element's two-pointer view cannot name

void sub_00000001400A1BC0();   // 0x00000001400A1BC0
void sub_0000000140145E20();   // 0x0000000140145E20

// 0x0000000140079DA0
bool sub_0000000140079DA0()
{
    g_0000000141EC15F4 = 0;
    if (g_0000000141D6826D)
    {
        sub_00000001400A1BC0();
        for (int i = 0; i < 8; ++i)
            g_0000000141E12220[i].nState = 0x130013;
        return false;
    }
    sub_0000000140145E20();
    g_0000000141EC1664 = 1;
    return false;
}
