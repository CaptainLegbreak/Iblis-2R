struct sub_0000000140EDD620_Args
{
    void* pData;                                     // +0x00
    char _unk0x08[0x8];
    int nSize;                                       // +0x10
};

void* sub_0000000140F11930(void* pObject, int nArg2, void* pData, int nSize, int nArg5);   // 0x0000000140F11930

// 0x0000000140EDD620
void* sub_0000000140EDD620(void* pObject, const sub_0000000140EDD620_Args* pArgs)
{
    return sub_0000000140F11930(pObject, 0x10, pArgs->pData, pArgs->nSize, 0x260);
}
