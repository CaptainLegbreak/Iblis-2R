void sub_0000000140A37810(char* pThis);   // 0x0000000140A37810

// 0x0000000140A30E50
void sub_0000000140A30E50(char* pThis)
{
    if (*(void**)(pThis + 0x20))
        sub_0000000140A37810(pThis - 0x20);
}
