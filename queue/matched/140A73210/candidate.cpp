void sub_0000000140A61800(void* pData);   // 0x0000000140A61800

// 0x0000000140A73210
void sub_0000000140A73210(char* pThis)
{
    void* pData = *(void**)(pThis + 0x58);
    if (pData)
    {
        sub_0000000140A61800(pData);
    }
}
