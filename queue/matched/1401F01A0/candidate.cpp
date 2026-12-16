struct Owner_1401F01A0
{
    char aUnk000[0x168];
    int aValues[8];                         // 0x168
    int nCount;                             // 0x188
    char aUnk18C[0x1B0 - 0x18C];
    int nCurrent;                           // 0x1B0
};

// Returns the index of the current value in the owner's value list, or 0 when it is not there.
// 0x00000001401F01A0
int sub_00000001401F01A0(Owner_1401F01A0* pOwner)
{
    int nIndex = -1;
    for (int i = 0; i < pOwner->nCount; ++i)
    {
        if (pOwner->aValues[i] == pOwner->nCurrent)
        {
            nIndex = i;
            break;
        }
    }
    return nIndex != -1 ? nIndex : 0;
}
