// At exit: destroys the nine 8-byte elements of the global array that ends at 0x0000000141E4F6A8, last first.
void sub_0000000140959A30(void* pElement);   // 0x0000000140959A30
extern void* g_0000000141E4F6A8;     // 0x0000000141E4F6A8

// 0x00000001415BC2B0
void sub_00000001415BC2B0()
{
    unsigned long long n = 9;
    void** pElement = &g_0000000141E4F6A8;   // one past the last element
    do
    {
        --pElement;
        sub_0000000140959A30(pElement);
    } while (--n);
}
