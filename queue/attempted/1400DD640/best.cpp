struct Object_1400DD640
{
    unsigned int nKind;                  // 0x00
    int nIndex;                          // 0x04
    unsigned char pad08[0x0C - 0x08];
    int nDefaultValue;                   // 0x0C
    unsigned char pad10[0x40 - 0x10];
    void* pOverride;                     // 0x40
    unsigned char pad48[0x58 - 0x48];
    int nOverrideValue;                  // 0x58
    unsigned char pad5C[0x128 - 0x5C];
    unsigned char nFlags;                // 0x128

    int GetValue() const
    {
        if (nKind <= 1 && pOverride)
            return nOverrideValue;
        return nDefaultValue;
    }
};

void sub_0000000140293F90(Object_1400DD640* pObject, unsigned int* pKind, int* pIndex, int* pValue);   // 0x0000000140293F90

inline int GetHookedValue(Object_1400DD640* pObject)
{
    unsigned int nKind = pObject->nKind;
    int nIndex = pObject->nIndex;
    int nValue = pObject->GetValue();
    sub_0000000140293F90(pObject, &nKind, &nIndex, &nValue);
    return nValue;
}

// 0x00000001400DD640
int sub_00000001400DD640(Object_1400DD640* pObject)
{
    if (!pObject)
        return 0;
    if (pObject->nFlags & 8)
        return GetHookedValue(pObject);
    return pObject->GetValue();
}
