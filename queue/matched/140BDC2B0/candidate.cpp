// Allocates count * size bytes through sub_0000000141585E48.
void* sub_0000000141585E48(unsigned int nSize);   // 0x0000000141585E48
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140BDC2B0
void* sub_0000000140BDC2B0(void* pUnused, unsigned int nCount, unsigned int nSize)
{
    return sub_0000000141585E48(nCount * nSize);
}
