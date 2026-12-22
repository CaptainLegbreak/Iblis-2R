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

struct Coords_1400DD640
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

void sub_0000000140293F90(Object_1400DD640* pObject, unsigned int* pKind, int* pIndex, int* pValue);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes

inline int GetHookedValue(Object_1400DD640* pObject)
{
    // non-original: volatile keeps this read apart from the caller's, as in the original.
    const unsigned int nRead = *(const volatile unsigned int*)&pObject->nKind;
    const int nReadIndex = *(const volatile int*)&pObject->nIndex;
    unsigned int nKind = nRead;
    int nIndex = nReadIndex;
    int nValue;
    if (nRead <= 1 && pObject->pOverride)
        nValue = pObject->nOverrideValue;
    else
    {
        // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
        // that 0x140293F90 never reads and that link-time code generation dropped.
        Coords_1400DD640 tCoords = *reinterpret_cast<Coords_1400DD640*>(&pObject->nIndex);
        nValue = tCoords.Get(2);
    }
    sub_0000000140293F90(pObject, &nKind, &nIndex, &nValue);
    return nValue;
}

// 0x00000001400DD640
int sub_00000001400DD640(Object_1400DD640* pObject)
{
    if (pObject)
    {
        if (!(pObject->nFlags & 8))
            return pObject->GetValue();
        return GetHookedValue(pObject);
    }
    return 0;
}
