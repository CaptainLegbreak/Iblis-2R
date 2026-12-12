void sub_000000014157AA04(void* p); // 0x000000014157AA04
// iblis: differs the callee frees its argument (rcx is set to *pp before the call); the void() declaration elsewhere drops it

// 0x00000001407C34F0
void sub_00000001407C34F0(void** pp)
{
    if (*pp)
        sub_000000014157AA04(*pp);
    *pp = 0;
}
