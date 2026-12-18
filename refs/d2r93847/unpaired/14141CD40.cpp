// 0x000000014141CD40  passes two arguments to the virtual function at +0x58 of the object 0x140642330 returns
// Shape of the verified 0x14141CE90 (one argument, +0x68).

struct sub_0000000140642330_Object;

struct sub_000000014141CD40_VTable
{
    void* pfUnknown[0xB];                                                        // +0x00
    void (*pfFunction)(sub_0000000140642330_Object* pThis, void* pArg1, void* pArg2);  // +0x58
};

struct sub_0000000140642330_Object
{
    sub_000000014141CD40_VTable* pVTable;                  // +0x00
};

sub_0000000140642330_Object* sub_0000000140642330();   // 0x0000000140642330

// 0x000000014141CD40
void sub_000000014141CD40(void* pUnused, void* pArg1, void* pArg2)
{
    sub_0000000140642330_Object* pObject = sub_0000000140642330();
    pObject->pVTable->pfFunction(pObject, pArg1, pArg2);
}
