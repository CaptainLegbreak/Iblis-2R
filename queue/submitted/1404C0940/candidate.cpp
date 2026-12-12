struct D2UnknownStrc
{
    int nType;                              // 0x00
    char unk0x04[0x0C - 0x04];
    int nClass;                             // 0x0C
};

// 0x00000001404C0940
void sub_00000001404C0940(D2UnknownStrc* pUnit, D2UnknownStrc* pIgnore, int* pCount)
{
    if (pUnit != pIgnore && pUnit && pUnit->nClass != 0 && pUnit->nClass != 12)
        ++*pCount;
}
