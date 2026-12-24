void sub_00000001409C5EB0(void* pThis);   // 0x00000001409C5EB0

// 0x00000001409C2C10
void sub_00000001409C2C10(char* pThis)
{
    if (*(void**)(pThis + 0x40))
    {
        sub_00000001409C5EB0(pThis);
    }
}
