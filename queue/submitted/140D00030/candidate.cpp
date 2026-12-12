void sub_0000000140CBCBB0(void* pThis);   // 0x0000000140CBCBB0

// 0x0000000140D00030
void sub_0000000140D00030(char* pThis)
{
    *(unsigned char*)(pThis + 0x2E0) = 1;
    sub_0000000140CBCBB0(pThis);
}
