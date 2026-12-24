unsigned char sub_00000001413A5380(void* pObject);   // 0x00000001413A5380

// 0x0000000140A81570
bool sub_0000000140A81570(void* pObject, int* pMask)
{
    return (*pMask & (1 << sub_00000001413A5380(pObject))) != 0;
}
