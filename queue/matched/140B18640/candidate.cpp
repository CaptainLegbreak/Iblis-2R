struct Item_140B18640
{
    unsigned char aUnknown00[0x10];         // 0x00
    bool bHasValue;                         // 0x10
    int nValue;                             // 0x14
    long long nId;                          // 0x18
};

bool sub_0000000140B18540(const Item_140B18640* pLeft, const Item_140B18640* pRight);   // 0x0000000140B18540
// iblis: differs sub_140B18540 compares the shared base of several item types; 0x140B185C0 passes another derived type

// 0x0000000140B18640
bool sub_0000000140B18640(const Item_140B18640* pLeft, const Item_140B18640* pRight)
{
    if (pLeft == pRight)
    {
        return true;
    }
    if (!sub_0000000140B18540(pLeft, pRight))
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
