void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130

// 0x0000000140326D70
void sub_0000000140326D70(char* pThis, void* pData, int nCount)
{
    sub_000000014005F130(*(void**)(pThis + 8), pData, nCount);
}
