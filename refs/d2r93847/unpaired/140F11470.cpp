// When 0x140F13770 reports a positive count, calls slot 6 of the interface at +0x20 of the +0x08 object. Written
// from the disassembly.

struct sub_0000000140F11470_Interface;

struct sub_0000000140F11470_InterfaceVTable
{
    void* aUnknown[6];
    void (*pfUpdate)(sub_0000000140F11470_Interface* pThis);   // +0x30
};

struct sub_0000000140F11470_Interface
{
    const sub_0000000140F11470_InterfaceVTable* pVTable;
};

struct sub_0000000140F11470_Object
{
    char _unk0x00[0x20];
    sub_0000000140F11470_Interface tInterface;       // +0x20
};

struct sub_0000000140F11470_Self
{
    char _unk0x00[0x8];
    sub_0000000140F11470_Object* pObject;            // +0x08
};

int sub_0000000140F13770(sub_0000000140F11470_Self* pSelf);   // 0x0000000140F13770

// 0x0000000140F11470
void sub_0000000140F11470(sub_0000000140F11470_Self* pSelf)
{
    if (sub_0000000140F13770(pSelf) > 0)
    {
        sub_0000000140F11470_Interface* pInterface = &pSelf->pObject->tInterface;
        pInterface->pVTable->pfUpdate(pInterface);
    }
}
