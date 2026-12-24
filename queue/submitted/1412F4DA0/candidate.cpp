// Forwards the referenced byte and 32-bit value to sub_00000001412F0550.
void sub_00000001412F0550(void* pObject, unsigned char nByte, int nValue, unsigned short nPort);   // 0x00000001412F0550

// 0x00000001412F4DA0
void sub_00000001412F4DA0(void* pObject, const unsigned char* pByte, const int* pValue, const unsigned short* pPort)
{
    return sub_00000001412F0550((char*)pObject + 8, *pByte, *pValue, *pPort);
}
