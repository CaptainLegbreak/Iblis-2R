// True when the mask has the bit 0x141A64E10 returns for the object.

unsigned char sub_0000000141A64E10(void* pObject);   // 0x0000000141A64E10

// 0x000000014113D140
bool sub_000000014113D140(void* pObject, const int* pMask)
{
    const int nMask = *pMask;
    return (nMask & (1 << sub_0000000141A64E10(pObject))) != 0;
}
