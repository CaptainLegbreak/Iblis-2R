// Runs 0x14178C000 with both arguments and returns the second.

void sub_000000014178C000(void* pArg0, void* pArg1);   // 0x000000014178C000

// 0x000000014178C380
void* sub_000000014178C380(void* pArg0, void* pArg1)
{
    sub_000000014178C000(pArg0, pArg1);
    return pArg1;
}
