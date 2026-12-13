struct sub_0000000140DAFDB0_Object
{
    virtual int Apply(void* pValue) = 0;

    unsigned char aUnknown08[0x208];
    bool bApplied;
};

// 0x0000000140DAFDB0
int sub_0000000140DAFDB0(sub_0000000140DAFDB0_Object* pObject, void* pValue)
{
    if (pValue != nullptr)
    {
        if (pObject->bApplied)
        {
            return 0;
        }
        int nResult = pObject->Apply(pValue);
        if (nResult != 0)
        {
            return nResult;
        }
        pObject->bApplied = true;
        return 0;
    }
    int nResult = pObject->Apply(nullptr);
    if (nResult != 0)
    {
        return nResult;
    }
    pObject->bApplied = false;
    return 0;
}
