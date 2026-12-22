struct D2UnknownIface
{
    virtual void V00();
    virtual void V01();
    virtual void V02(void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bArg5, bool bArg6);
};

// 0x0000000140648A80
void sub_0000000140648A80(D2UnknownIface* pThis, void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bArg5, bool bArg6)
{
    pThis->V02(pArg1, pArg2, pArg3, pArg4, bArg5, bArg6);
}
