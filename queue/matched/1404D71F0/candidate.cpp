void Release(void* pData);   // 0x00000001408AAD30
// iblis: differs the callee takes the pointer in rcx (tested non-null here); 0x1408A9F40 is a bare jmp and shows no argument

// 0x00000001404D71F0
void sub_00000001404D71F0(void** ppData)
{
    if (*ppData)
    {
        Release(*ppData);
    }
}
