unsigned char sub_00000001414341B0(void* pObject);   // 0x00000001414341B0

// 0x0000000140AFB300
bool sub_0000000140AFB300(void* pObject, int* pMask)
{
    return (*pMask & (1 << sub_00000001414341B0(pObject))) != 0;
}
