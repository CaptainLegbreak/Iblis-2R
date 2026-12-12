struct IUnknownIface
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(void* pResult);
};

// 0x0000000140ABEB30
void* sub_0000000140ABEB30(IUnknownIface* pThis, void* pResult)
{
    pThis->V08(pResult);
    return pResult;
}
