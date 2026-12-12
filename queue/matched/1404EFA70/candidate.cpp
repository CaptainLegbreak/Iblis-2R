struct Object_1404EFA70
{
    char _pad00[0x14];
    int nMode;                      // 0x14
    void* pFirst;                   // 0x18
    void* pSecond;                  // 0x20
    char _pad28[0x50 - 0x28];
    void* pPending;                 // 0x50
    char _pad58[0x2F0 - 0x58];
    bool bBusy;                     // 0x2F0
};

// 0x00000001404EFA70
bool sub_00000001404EFA70(Object_1404EFA70* pObject)
{
    int nMode = pObject->nMode;
    if (nMode == 1)
    {
        return false;
    }
    if (nMode == 3)
    {
        if (pObject->pFirst)
        {
            return false;
        }
    }
    else if (nMode == 2)
    {
        if (pObject->pSecond)
        {
            return false;
        }
    }

    if (pObject->bBusy)
    {
        return false;
    }
    if (pObject->pPending)
    {
        return false;
    }
    return true;
}
