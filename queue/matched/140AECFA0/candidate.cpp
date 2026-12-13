void sub_0000000140ADB590(void* pData);   // 0x0000000140ADB590

// 0x0000000140AECFA0
void sub_0000000140AECFA0(char* pThis)
{
    void* pData = *(void**)(pThis + 0x58);
    if (pData)
    {
        sub_0000000140ADB590(pData);
    }
}
