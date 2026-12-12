// Calls the ninth virtual function of the child at +0x08 of the second argument.

class sub_0000000140A2B2D0_Child
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
};

struct sub_0000000140A2B2D0_Object
{
    char unk0x00[0x8];
    sub_0000000140A2B2D0_Child* pChild;   // +0x08
};

// 0x0000000140A2B2D0
void sub_0000000140A2B2D0(void* pUnused, sub_0000000140A2B2D0_Object* pObject)
{
    pObject->pChild->Function8();
}
