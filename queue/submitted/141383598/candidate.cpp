// Forwards the referenced byte and 32-bit value to sub_000000014137EDA0.
void sub_000000014137EDA0(void* pObject, unsigned char nByte, int nValue);   // 0x000000014137EDA0

// 0x0000000141383598
void sub_0000000141383598(void* pObject, const unsigned char* pByte, const int* pValue)
{
    return sub_000000014137EDA0(pObject, *pByte, *pValue);
}
