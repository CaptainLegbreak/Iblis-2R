struct sub_0000000140A9E830_Item
{
    unsigned char aUnknown00[0x10];
    int nId;
};

bool sub_0000000140A9E7B0(const sub_0000000140A9E830_Item* pLeft, const sub_0000000140A9E830_Item* pRight);   // 0x0000000140A9E7B0

// 0x0000000140A9E830
bool sub_0000000140A9E830(const sub_0000000140A9E830_Item* pLeft, const sub_0000000140A9E830_Item* pRight)
{
    if (pLeft == pRight)
    {
        return true;
    }
    if (!sub_0000000140A9E7B0(pLeft, pRight))
    {
        return false;
    }
    return pLeft->nId == pRight->nId;
}
