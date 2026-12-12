struct D2UnknownIface
{
    virtual void V00();
    virtual void V01();
    virtual void V02(void* pArg1, void* pArg2, void* pArg3, bool bArg4, bool bArg5);
};

// 0x0000000140648A80
void sub_0000000140648A80(D2UnknownIface* pThis, void* pArg1, void* pArg2, void* pArg3, bool bArg4, bool bArg5)
{
    pThis->V02(pArg1, pArg2, pArg3, bArg4, bArg5);
}
