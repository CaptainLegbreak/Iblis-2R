// WinMain.cpp: the window's size from the D2R window (0x1406545D0) when 0x140846210 says so, else the stored screen
// size (0x1422A0D68/0x1422A0D6C). Written from the disassembly.

struct D2RWindowSizeStrc
{
    int nWidth;
    int nHeight;
};

bool sub_0000000140846210();   // 0x0000000140846210
D2RWindowSizeStrc sub_00000001406545D0();   // 0x00000001406545D0
// iblis: differs its definition (0x1406545D0, this lane) returns the 8-byte size by value
extern int gnScreenWidth_00000001422A0D68;   // 0x00000001422A0D68
extern int g_00000001422A0D6C;   // 0x00000001422A0D6C

// 0x000000014007F4D0
D2RWindowSizeStrc sub_000000014007F4D0()
{
    if (sub_0000000140846210())
        return sub_00000001406545D0();
    D2RWindowSizeStrc tSize;
    tSize.nWidth = gnScreenWidth_00000001422A0D68;
    tSize.nHeight = g_00000001422A0D6C;
    return tSize;
}
