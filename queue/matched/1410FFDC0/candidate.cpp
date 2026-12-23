// Calls sub_00000001410FFDD0 with the referenced value when it is not zero.
struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0

// 0x00000001410FFDC0
void sub_00000001410FFDC0(void* pObject, const int* pValue)
{
    if (int nValue = *pValue)
    {
        sub_00000001410FFDD0((Owner_1410FFDD0*)pObject, nValue);
    }
}
