// Stores what 0x14122C310 returns in the second argument's slot and returns that slot.

struct sub_0000000141B51A10_Stamp
{
    unsigned long long nValue;                       // +0x00
};

unsigned long long sub_000000014122C310();   // 0x000000014122C310

// 0x0000000141B51A10
sub_0000000141B51A10_Stamp* sub_0000000141B51A10(void* pUnused, sub_0000000141B51A10_Stamp* pStamp)
{
    pStamp->nValue = sub_000000014122C310();
    return pStamp;
}
