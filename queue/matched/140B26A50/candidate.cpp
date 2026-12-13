struct D2Object140B26A50Strc
{
    char pad0x00[0x10];
    void* p10;                          // 0x10
    int nSeen;                          // 0x18
    int nCurrent;                       // 0x1C
};

// 0x0000000140B26A50
int sub_0000000140B26A50(D2Object140B26A50Strc* pObject, void** ppOut)
{
    *ppOut = pObject->p10;
    int nCurrent = pObject->nCurrent;
    if (nCurrent == pObject->nSeen)
    {
        return 0;
    }

    pObject->nSeen = nCurrent;
    return nCurrent;
}
