struct Item_140A9E8B0
{
    unsigned char aUnknown00[0x10];         // 0x00
    bool bHasValue;                         // 0x10
    int nValue;                             // 0x14
    long long nId;                          // 0x18
};

bool sub_0000000140A9E7B0(const Item_140A9E8B0* pLeft, const Item_140A9E8B0* pRight);   // 0x0000000140A9E7B0
// iblis: differs sub_140A9E7B0 compares the shared base of several item types; 0x140A9E830 passes another derived type

// 0x0000000140A9E8B0
bool sub_0000000140A9E8B0(const Item_140A9E8B0* pLeft, const Item_140A9E8B0* pRight)
{
    if (pLeft == pRight)
    {
        return true;
    }
    if (!sub_0000000140A9E7B0(pLeft, pRight))
    {
        return false;
    }
    if (pLeft->bHasValue != pRight->bHasValue)
    {
        return false;
    }
    if (pLeft->bHasValue && pLeft->nValue != pRight->nValue)
    {
        return false;
    }
    return pLeft->nId == pRight->nId;
}
