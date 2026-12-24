void sub_00000001409C4B20(char* pThis);   // 0x00000001409C4B20

// 0x00000001409BE240
void sub_00000001409BE240(char* pThis)
{
    if (*(void**)(pThis + 0x20))
        sub_00000001409C4B20(pThis - 0x20);
}
