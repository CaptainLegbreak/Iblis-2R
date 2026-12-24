struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820

// 0x000000014107E310
void sub_000000014107E310(char* pThis, const int* pValue)
{
    int nValue = *pValue;
    if (nValue)
        sub_000000014107B820((Owner_14107B820*)(*(void**)(pThis + 8)), nValue);
}
