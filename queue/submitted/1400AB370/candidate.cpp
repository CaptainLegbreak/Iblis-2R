bool sub_000000014015A330();   // 0x000000014015A330

// 0x00000001400AB370
int sub_00000001400AB370(void* unused, int* p)
{
    int n = *p;
    if (!sub_000000014015A330() && n == 2)
        n = 0;
    return n;
}
