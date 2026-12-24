struct Source_140A76CA0
{
    virtual void* Vfunc0();
    virtual void* Vfunc1();
    virtual void* Vfunc2();
    virtual void* Vfunc3();
    virtual void* GetData(int* pSize, void* pContext);
};

void* sub_0000000140A76CE0(Source_140A76CA0* pSource, void* pData, int nSize, void* pContext);   // 0x0000000140A76CE0

// 0x0000000140A76CA0
void* sub_0000000140A76CA0(Source_140A76CA0* pSource, void* pContext)
{
    int nSize;
    void* pData = pSource->GetData(&nSize, pContext);
    return sub_0000000140A76CE0(pSource, pData, nSize, pContext);
}
