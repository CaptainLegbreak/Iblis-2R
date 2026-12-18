// True unless 0x140077D80 holds, when the current entry's kind (0x1405F5EB0 of 0x1409FC1A0(0x1409FBEC0())) is 8.
// Written from the disassembly.

bool sub_0000000140077D80();   // 0x0000000140077D80
int sub_00000001409FBEC0();   // 0x00000001409FBEC0
void* sub_00000001409FC1A0(int nIndex);   // 0x00000001409FC1A0
// iblis: differs called here with the int index 0x1409FBEC0 returns
int sub_00000001405F5EB0(void* pObject);   // 0x00000001405F5EB0

// 0x00000001408476A0
bool sub_00000001408476A0()
{
    if (!sub_0000000140077D80())
        return sub_00000001405F5EB0(sub_00000001409FC1A0(sub_00000001409FBEC0())) == 8;
    return false;
}
