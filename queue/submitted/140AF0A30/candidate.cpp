struct Source_140AF0A30
{
    virtual void* Vfunc0();
    virtual void* Vfunc1();
    virtual void* Vfunc2();
    virtual void* Vfunc3();
    virtual void* GetData(int* pSize, void* pContext);
};

void* sub_0000000140AF0A70(Source_140AF0A30* pSource, void* pData, int nSize, void* pContext);   // 0x0000000140AF0A70

// 0x0000000140AF0A30
void* sub_0000000140AF0A30(Source_140AF0A30* pSource, void* pContext)
{
    int nSize;
    void* pData = pSource->GetData(&nSize, pContext);
    return sub_0000000140AF0A70(pSource, pData, nSize, pContext);
}
