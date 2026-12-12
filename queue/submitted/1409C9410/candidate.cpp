struct sub_00000001409C9410_Entry
{
    int nId;                                // 0x00
    char pad0x04[0x0C];
    int nValue;                             // 0x10
    bool bFlag;                             // 0x14
};

struct sub_00000001409C9410_Owner
{
    char pad0x00[0xA8];
    sub_00000001409C9410_Entry* pEntries;   // 0xA8
    unsigned long long nCount;              // 0xB0
};

struct sub_00000001409C9410_Setter
{
    void* pUnk00;                           // 0x00
    sub_00000001409C9410_Owner* pOwner;     // 0x08
    int nId;                                // 0x10
};

// 0x00000001409C9410
void sub_00000001409C9410(sub_00000001409C9410_Setter* pThis, const int* pValue)
{
    int nValue = *pValue;
    sub_00000001409C9410_Entry* pEnd = pThis->pOwner->pEntries + pThis->pOwner->nCount;
    for (sub_00000001409C9410_Entry* pEntry = pThis->pOwner->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == pThis->nId)
        {
            pEntry->nValue = nValue;
            pEntry->bFlag = false;
            return;
        }
    }
}
