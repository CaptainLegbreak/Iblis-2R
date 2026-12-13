struct Object_0000000140D9BCD0
{
    virtual void Slot0();
    virtual int Apply(void* pValue);
    char pad8[0x50 - 8];
    bool bApplied;
};

// 0x0000000140D9BCD0
int sub_0000000140D9BCD0(Object_0000000140D9BCD0* pObject, void* pValue)
{
    if (pValue)
    {
        if (pObject->bApplied)
            return 0;
        int nResult = pObject->Apply(pValue);
        if (nResult)
            return nResult;
        pObject->bApplied = true;
        return 0;
    }
    int nResult = pObject->Apply(nullptr);
    if (nResult)
        return nResult;
    pObject->bApplied = false;
    return 0;
}
