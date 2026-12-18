// 0x0000000141BBAF80  notifies the interface at +0x00 (first virtual, with the first two arguments) and continues
// with 0x141BBA7B0 and the last two
// D2R-only.

struct sub_0000000141BBAF80_Interface
{
    virtual void Notify(void* pArg1, void* pArg2);
};

struct sub_0000000141BBAF80_Object
{
    sub_0000000141BBAF80_Interface* pInterface;        // +0x00
};

void sub_0000000141BBA7B0(sub_0000000141BBAF80_Object* pObject, void* pArg3, void* pArg4);   // 0x0000000141BBA7B0

// 0x0000000141BBAF80
void sub_0000000141BBAF80(sub_0000000141BBAF80_Object* pObject, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pObject->pInterface->Notify(pArg1, pArg2);
    sub_0000000141BBA7B0(pObject, pArg3, pArg4);
}
