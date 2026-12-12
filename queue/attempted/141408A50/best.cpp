struct Owner_141408A50
{
    void* pHeader;                  // 0x00
    char* pBuffer;                  // 0x08
    unsigned long long nLength;     // 0x10
    char _pad18[0x30 - 0x18];
    int nCount;                     // 0x30
    char _pad34[0x38 - 0x34];
    char tList[0x50 - 0x38];        // 0x38
    int nState;                     // 0x50
};

void sub_00000001407245B0(void* pList);   // 0x00000001407245B0

// 0x0000000141408A50
void sub_0000000141408A50(Owner_141408A50* pOwner)
{
    pOwner->nState = 0;
    sub_00000001407245B0(pOwner->tList);
    pOwner->nCount = 0;
    pOwner->pBuffer[0] = 0;
    pOwner->nLength = 0;
}
