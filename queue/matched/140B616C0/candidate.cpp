// Allocates count * size bytes through sub_00000001414F7728.
void* sub_00000001414F7728(unsigned int nSize);   // 0x00000001414F7728
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140B616C0
void* sub_0000000140B616C0(void* pUnused, unsigned int nCount, unsigned int nSize)
{
    return sub_00000001414F7728(nCount * nSize);
}
