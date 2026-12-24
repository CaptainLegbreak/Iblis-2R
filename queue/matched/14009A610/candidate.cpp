bool sub_000000014012F310();   // 0x000000014012F310

// 0x000000014009A610
int sub_000000014009A610(void* unused, int* p)
{
    int n = *p;
    if (!sub_000000014012F310() && n == 2)
        n = 0;
    return n;
}
