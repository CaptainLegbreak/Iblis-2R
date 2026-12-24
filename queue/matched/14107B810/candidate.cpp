// Calls sub_000000014107B820 with the referenced value when it is not zero.
struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820

// 0x000000014107B810
void sub_000000014107B810(void* pObject, const int* pValue)
{
    if (int nValue = *pValue)
    {
        sub_000000014107B820((Owner_14107B820*)pObject, nValue);
    }
}
