// Calls the seventh virtual function of the child at +0x10 with the caller's four other arguments.

class sub_0000000140BFD9A0_Child
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

struct sub_0000000140BFD9A0_Object
{
    char unk0x00[0x10];
    sub_0000000140BFD9A0_Child* pChild;   // +0x10
};

// 0x0000000140BFD9A0
void sub_0000000140BFD9A0(sub_0000000140BFD9A0_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return pObject->pChild->Function6(pFirst, pSecond, pThird, pFourth);
}
