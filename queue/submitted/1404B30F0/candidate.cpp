struct D2UnknownStrc
{
    int nType;                              // 0x00
    char unk0x04[0x0C - 0x04];
    int nClass;                             // 0x0C
};

// 0x00000001404B30F0
void sub_00000001404B30F0(D2UnknownStrc* pUnit, bool* pResult)
{
    if (!pUnit || (pUnit->nType == 1 && (pUnit->nClass == 0 || pUnit->nClass == 12)))
        *pResult = true;
}
