// Calls the second virtual function of the child at +0x08 with the caller's four other arguments.

class sub_0000000140AAF230_Child
{
public:
    virtual void Function0();
    virtual void Function1(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

struct sub_0000000140AAF230_Object
{
    char unk0x00[0x8];
    sub_0000000140AAF230_Child* pChild;   // +0x08
};

// 0x0000000140AAF230
void sub_0000000140AAF230(sub_0000000140AAF230_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return pObject->pChild->Function1(pFirst, pSecond, pThird, pFourth);
}
