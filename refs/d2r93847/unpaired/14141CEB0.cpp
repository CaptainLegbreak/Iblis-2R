// Passes the argument to the virtual function at +0x50 of the object 0x140642330 returns.

struct sub_000000014141CEB0_Object;

struct sub_000000014141CEB0_VTable
{
    void* pfUnknown[0xA];                                                        // +0x00
    void (*pfFunction)(sub_000000014141CEB0_Object* pThis, void* pArg);                  // +0x50
};

struct sub_000000014141CEB0_Object
{
    sub_000000014141CEB0_VTable* pVTable;                  // +0x00
};

sub_000000014141CEB0_Object* sub_0000000140642330();   // 0x0000000140642330

// 0x000000014141CEB0
void sub_000000014141CEB0(void* pUnused, void* pArg)
{
    sub_000000014141CEB0_Object* pObject = sub_0000000140642330();
    pObject->pVTable->pfFunction(pObject, pArg);
}
