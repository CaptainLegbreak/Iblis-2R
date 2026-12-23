struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0

// 0x00000001410FEFC0
void sub_00000001410FEFC0(void* pThis, char* pData)
{
    int nValue = *(int*)(pData + 0x18);
    if (nValue)
    {
        sub_00000001410FFDD0((Owner_1410FFDD0*)pThis, nValue);
    }
}
