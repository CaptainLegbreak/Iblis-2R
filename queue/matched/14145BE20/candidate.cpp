struct D2UnknownIface
{
    virtual void V00(); virtual void V01();
    virtual void V02(void* pArg, void* pData);
};

struct D2UnknownOwnerStrc
{
    char unk0x00[0xB8];
    D2UnknownIface* pHandler;               // 0xB8
};

struct D2Local_14145BE20
{
    void* p00;                              // 0x00
    D2UnknownOwnerStrc* pOwner;             // 0x08
    char data10[8];                         // 0x10
};

// 0x000000014145BE20
void sub_000000014145BE20(D2Local_14145BE20* pThis, void* pArg)
{
    pThis->pOwner->pHandler->V02(pArg, pThis->data10);
}
