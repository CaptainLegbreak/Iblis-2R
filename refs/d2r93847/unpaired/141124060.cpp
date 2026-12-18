struct sub_0000000141124060_Self
{
    char _unk0x00[0x34];
    int nCount;                                      // +0x34
    void* pObject;                                   // +0x38
};

void sub_0000000141A64A20(void* pObject);   // 0x0000000141A64A20

// 0x0000000141124060
void sub_0000000141124060(sub_0000000141124060_Self* pSelf)
{
    if (pSelf->pObject)
    {
        sub_0000000141A64A20(pSelf->pObject);
        pSelf->pObject = nullptr;
        pSelf->nCount = 0;
    }
}
