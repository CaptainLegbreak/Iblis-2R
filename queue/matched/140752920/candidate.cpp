void sub_00000001414E8158(void* p); // 0x00000001414E8158
// iblis: differs the callee frees its argument (rcx is set to *pp before the call); the void() declaration elsewhere drops it

// 0x0000000140752920
void sub_0000000140752920(void** pp)
{
    if (*pp)
        sub_00000001414E8158(*pp);
    *pp = 0;
}
