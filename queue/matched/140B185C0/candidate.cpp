struct sub_0000000140B185C0_Item
{
    unsigned char aUnknown00[0x10];
    int nId;
};

bool sub_0000000140B18540(const sub_0000000140B185C0_Item* pLeft, const sub_0000000140B185C0_Item* pRight);   // 0x0000000140B18540

// 0x0000000140B185C0
bool sub_0000000140B185C0(const sub_0000000140B185C0_Item* pLeft, const sub_0000000140B185C0_Item* pRight)
{
    if (pLeft == pRight)
    {
        return true;
    }
    if (!sub_0000000140B18540(pLeft, pRight))
    {
        return false;
    }
    return pLeft->nId == pRight->nId;
}
