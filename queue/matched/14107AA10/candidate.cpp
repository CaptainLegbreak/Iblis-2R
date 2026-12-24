struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820

// 0x000000014107AA10
void sub_000000014107AA10(void* pThis, char* pData)
{
    int nValue = *(int*)(pData + 0x18);
    if (nValue)
    {
        sub_000000014107B820((Owner_14107B820*)pThis, nValue);
    }
}
