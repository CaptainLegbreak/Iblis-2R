// Forwards to sub_00000001414EC890 with true as the second argument.
void sub_00000001414EC890(void* pObject, bool bFlag, int nValue);   // 0x00000001414EC890

// 0x00000001414EC880
void sub_00000001414EC880(void* pObject, int nValue)
{
    return sub_00000001414EC890(pObject, true, nValue);
}
