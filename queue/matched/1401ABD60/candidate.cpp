void sub_00000001401ABBA0(bool bValue);   // 0x00000001401ABBA0

// 0x00000001401ABD60
void sub_00000001401ABD60(char* pThis)
{
    sub_00000001401ABBA0(*(int*)(pThis + 0xC) != 0);
}
