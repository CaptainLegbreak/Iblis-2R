// Calls the fifth virtual function of the child at +0x08 with the caller's four other arguments.

class sub_0000000140C79290_Child
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

struct sub_0000000140C79290_Object
{
    char unk0x00[0x8];
    sub_0000000140C79290_Child* pChild;   // +0x08
};

// 0x0000000140C79290
void sub_0000000140C79290(sub_0000000140C79290_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return pObject->pChild->Function4(pFirst, pSecond, pThird, pFourth);
}
