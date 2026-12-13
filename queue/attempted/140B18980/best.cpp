struct Key_140B18980
{
    char unk0x00[0x18];
    unsigned short nType;                   // 0x18
    char unk0x1A[0x6];
    unsigned long long nFirst;              // 0x20
    unsigned long long nSecond;             // 0x28
};

bool sub_0000000140B18540(Key_140B18980* pLeft, Key_140B18980* pRight);   // 0x0000000140B18540

// Equality: same object, or the base comparison passes and the type and both values match.
// 0x0000000140B18980
bool sub_0000000140B18980(Key_140B18980* pLeft, Key_140B18980* pRight)
{
    if (pLeft == pRight)
        return true;
    bool bEqual = sub_0000000140B18540(pLeft, pRight);
    if (bEqual)
        bEqual = pLeft->nType == pRight->nType && pLeft->nFirst == pRight->nFirst && pLeft->nSecond == pRight->nSecond;
    return bEqual;
}
