// True when the kind at the start of the object is 7, 8, 9, 13 or 14.

// 0x00000001413BC470
bool sub_00000001413BC470(const int* pKind)
{
    const int nKind = *pKind;
    return (nKind >= 7 && nKind <= 9) || (nKind >= 13 && nKind <= 14);
}
