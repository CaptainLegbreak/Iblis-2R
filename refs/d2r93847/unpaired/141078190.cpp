struct sub_0000000141078190_Self
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    char _unk0x0C[0x1C];
    void* pExtra;                                    // +0x28
    void* pOwner;                                    // +0x30
};

void sub_0000000141048FE0(void* pOwner, void* pData);   // 0x0000000141048FE0

// 0x0000000141078190
void sub_0000000141078190(sub_0000000141078190_Self* pSelf)
{
    sub_0000000141048FE0(pSelf->pOwner, pSelf->pData);
    pSelf->nCount = 0;
    pSelf->pData = nullptr;
    pSelf->pExtra = nullptr;
}
