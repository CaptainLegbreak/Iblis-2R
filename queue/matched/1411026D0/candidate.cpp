struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0

// 0x00000001411026D0
void sub_00000001411026D0(char* pThis, const int* pValue)
{
    int nValue = *pValue;
    if (nValue)
        sub_00000001410FFDD0((Owner_1410FFDD0*)(*(void**)(pThis + 8)), nValue);
}
