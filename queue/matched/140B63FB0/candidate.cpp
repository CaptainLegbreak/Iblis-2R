void sub_00000001414E8158(void* a0);   // 0x00000001414E8158
// iblis: differs the caller moves its second argument into rcx just before the tail jump, so the callee takes a pointer

// 0x0000000140B63FB0
void sub_0000000140B63FB0(void* pThis, void* pBlock)
{
    if (pBlock)
        sub_00000001414E8158(pBlock);
}
