void sub_000000014157AA04(void* a0);   // 0x000000014157AA04
// iblis: differs the caller moves its second argument into rcx just before the tail jump, so the callee takes a pointer

// 0x0000000140BDEBA0
void sub_0000000140BDEBA0(void* pThis, void* pBlock)
{
    if (pBlock)
        sub_000000014157AA04(pBlock);
}
