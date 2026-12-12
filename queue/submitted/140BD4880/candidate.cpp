struct D2UnknownStrc
{
    char unk0x000[0x100];
    unsigned long long n100;                // 0x100
};

// 0x0000000140BD4880
int sub_0000000140BD4880(D2UnknownStrc* pLeft, D2UnknownStrc* pRight)
{
    if (pLeft->n100 > pRight->n100)
        return 1;
    return pLeft->n100 < pRight->n100 ? -1 : 0;
}
