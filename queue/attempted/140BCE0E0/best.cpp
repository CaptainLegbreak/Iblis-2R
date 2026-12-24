struct sub_0000000140BCE0E0_Entry
{
    unsigned long long nValue;      // +0x00
    char unk0x08[0x218];            // +0x08
    bool bActive;                   // +0x220
    char unk0x221[7];               // +0x221
};

struct sub_0000000140BCE0E0_Owner
{
    char unk0x00[0x18];                         // +0x00
    sub_0000000140BCE0E0_Entry* pEntries;       // +0x18
};


// 0x0000000140BCE0E0
int sub_0000000140BCE0E0(sub_0000000140BCE0E0_Owner* pOwner, const unsigned long long* pValue, unsigned long long nIndex)
{
    bool bNotEqual = false;
    if (pOwner->pEntries[nIndex].bActive && *pValue >= pOwner->pEntries[nIndex].nValue)
    {
        bNotEqual = *pValue != pOwner->pEntries[nIndex].nValue;
        return bNotEqual + 1;
    }
    return bNotEqual;
}
