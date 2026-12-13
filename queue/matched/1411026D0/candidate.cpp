void sub_00000001410FFDD0(void* p1, int n2);   // 0x00000001410FFDD0

// 0x00000001411026D0
void sub_00000001411026D0(char* pThis, const int* pValue)
{
    int nValue = *pValue;
    if (nValue)
        sub_00000001410FFDD0(*(void**)(pThis + 8), nValue);
}
