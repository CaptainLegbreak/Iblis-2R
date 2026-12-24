struct D2UnknownStrc
{
    int nType;                              // 0x00
    char unk0x04[0x0C - 0x04];
    int nClass;                             // 0x0C
};

// 0x0000000140474A60
void sub_0000000140474A60(D2UnknownStrc* pUnit, D2UnknownStrc* pIgnore, int* pCount)
{
    if (pUnit != pIgnore && pUnit && pUnit->nClass != 0 && pUnit->nClass != 12)
        ++*pCount;
}
