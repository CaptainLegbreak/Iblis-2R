struct Toggle_140DE4200
{
    virtual int Apply(void* pContext);
    char pad8[0x80 - 0x8];
    bool bApplied;          // 0x80
};

// 0x0000000140DE4200
int sub_0000000140DE4200(Toggle_140DE4200* pToggle, void* pContext)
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
