struct D2Object141421FB0Strc
{
    char pad0x00[0x10];
    int nOwnSize;                       // 0x10
    char pad0x14[0x34 - 0x14];
    int nTotalSize;                     // 0x34
    void** pChildren;                   // 0x38
    int nChildren;                      // 0x40
};

int sub_00000001413F6E80(void* pChild);   // 0x00000001413F6E80

// 0x0000000141421FB0
int sub_0000000141421FB0(D2Object141421FB0Strc* pObject)
{
    int nTotal = pObject->nChildren;
    for (int i = 0; i < pObject->nChildren; ++i)
    {
        nTotal += sub_00000001413F6E80(pObject->pChildren[i]);
    }
    nTotal += pObject->nOwnSize;
    pObject->nTotalSize = nTotal;
    return nTotal;
}
