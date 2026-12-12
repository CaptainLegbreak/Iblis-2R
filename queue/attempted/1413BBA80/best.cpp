struct Owner_1413BBA80
{
    char _pad00[0x10];
    int nBase;                      // 0x10
    char _pad14[0x30 - 0x14];
    bool bEnabled;                  // 0x30
    char _pad31[0x34 - 0x31];
    int nTotal;                     // 0x34
    void* pSource;                  // 0x38
};

int sub_0000000140A6BCC0(void* pSource);   // 0x0000000140A6BCC0

// 0x00000001413BBA80
int sub_00000001413BBA80(Owner_1413BBA80* pOwner)
{
    int nExtra = 0;
    if (pOwner->bEnabled)
    {
        nExtra = sub_0000000140A6BCC0(pOwner->pSource) + 1;
    }
    pOwner->nTotal = nExtra + pOwner->nBase;
    return pOwner->nTotal;
}
