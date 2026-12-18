// Calls slot 10 of the interface at +0x18 when its slot 4 reports bit 0. Written from the disassembly.

struct sub_00000001413C0190_Interface;

struct sub_00000001413C0190_InterfaceVTable
{
    void* aUnknown[4];
    unsigned char (*pfGetState)(sub_00000001413C0190_Interface* pThis);   // +0x20
    void* aUnknown28[5];
    void (*pfUpdate)(sub_00000001413C0190_Interface* pThis);   // +0x50
};

struct sub_00000001413C0190_Interface
{
    const sub_00000001413C0190_InterfaceVTable* pVTable;
};

struct sub_00000001413C0190_Self
{
    char _unk0x00[0x18];
    sub_00000001413C0190_Interface tInterface;       // +0x18
};

// 0x00000001413C0190
void sub_00000001413C0190(sub_00000001413C0190_Self* pSelf)
{
    sub_00000001413C0190_Interface* pInterface = &pSelf->tInterface;
    if (pInterface->pVTable->pfGetState(pInterface) & 1)
    {
        pInterface->pVTable->pfUpdate(pInterface);
    }
}
