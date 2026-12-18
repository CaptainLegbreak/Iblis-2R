// Stores what 0x141816F50 returns in the object and returns it.

struct sub_0000000141A430B0_Holder
{
    void* pValue;                                    // +0x00
};

void* sub_0000000141816F50(sub_0000000141A430B0_Holder* pHolder);   // 0x0000000141816F50

// 0x0000000141A430B0
sub_0000000141A430B0_Holder* sub_0000000141A430B0(sub_0000000141A430B0_Holder* pHolder)
{
    pHolder->pValue = sub_0000000141816F50(pHolder);
    return pHolder;
}
