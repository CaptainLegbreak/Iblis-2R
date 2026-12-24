// Forwards the second argument to sub_000000014027FAF0 with a zero second argument.
void sub_000000014027FAF0(void* pValue, unsigned char nType);   // 0x000000014027FAF0

// 0x000000014027FB90
void sub_000000014027FB90(void* pUnused, void* pValue)
{
    return sub_000000014027FAF0(pValue, 0);
}
