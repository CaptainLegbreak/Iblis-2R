void sub_000000014091C340(void* pData);   // 0x000000014091C340
// iblis: differs the callee takes the pointer in rcx (tested non-null here); 0x14091B550 is a bare jmp and shows no argument

// 0x0000000140545A40
void sub_0000000140545A40(void** ppData)
{
    if (*ppData)
    {
        sub_000000014091C340(*ppData);
    }
}
