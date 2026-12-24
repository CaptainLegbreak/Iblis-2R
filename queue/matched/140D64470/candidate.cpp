struct Toggle_140D64470
{
    virtual int Apply(void* pContext);
    char pad8[0x228 - 0x8];
    bool bApplied;          // 0x228
};

// 0x0000000140D64470
int sub_0000000140D64470(Toggle_140D64470* pToggle, void* pContext)
{
    if (pContext)
    {
        if (!pToggle->bApplied)
        {
            int nResult = pToggle->Apply(pContext);
            if (nResult)
                return nResult;
            pToggle->bApplied = true;
        }
        return 0;
    }
    int nResult = pToggle->Apply(nullptr);
    if (nResult)
        return nResult;
    pToggle->bApplied = false;
    return 0;
}
