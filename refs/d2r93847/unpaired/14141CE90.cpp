// Passes the argument to the virtual function at +0x68 of the object 0x140642330 returns.

struct sub_000000014141CE90_Object;

struct sub_000000014141CE90_VTable
{
    void* pfUnknown[0xD];                                                        // +0x00
    void (*pfFunction)(sub_000000014141CE90_Object* pThis, void* pArg);                  // +0x68
};

struct sub_000000014141CE90_Object
{
    sub_000000014141CE90_VTable* pVTable;                  // +0x00
};

sub_000000014141CE90_Object* sub_0000000140642330();   // 0x0000000140642330

// 0x000000014141CE90
void sub_000000014141CE90(void* pUnused, void* pArg)
{
    sub_000000014141CE90_Object* pObject = sub_0000000140642330();
    pObject->pVTable->pfFunction(pObject, pArg);
}
